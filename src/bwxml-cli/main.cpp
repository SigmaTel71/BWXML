/*
Copyright 2013-2014 hedger
Copyright 2026 Vitaly Orekhov

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

#include "args.h"
#include "progress.h"
#include "BWReader.h"
#include "BWWriter.h"

#include <iomanip>
#include <filesystem>
#include <format>
#include <mutex>
#include <thread>
#include <vector>
#include <algorithm>

void convert(std::string src, std::string dest, bool doPack)
{
	//std::cout << src << " -> " << dest << std::endl;
	if (doPack)
		BWPack::BWXMLWriter(src).saveTo(dest);
	else
		BWPack::BWXMLReader(src).saveTo(dest);
}

std::string FindCommonPrefix(const std::vector<std::filesystem::path>& paths)
{
	if (paths.size() < 2)
		return "";

	auto lenCmp = [](const std::filesystem::path& p1, const std::filesystem::path& p2){return p1.string().length() < p2.string().length(); };

	std::string s1, s2;
	s1 = (*std::min_element(paths.begin(), paths.end(), lenCmp)).string();
	s2 = (*std::max_element(paths.begin(), paths.end(), lenCmp)).string();

	for (size_t i=0; i<s1.length(); ++i)
	{
		if (s1[i] != s2[i])
		{
			s1 = s1.substr(0, i);
			break;
		}
	}

	std::filesystem::path s1p(s1);
	if (!exists(s1p))
		s1 = s1p.parent_path().string();
	return s1;
}

int main(int argc, char* argv[])
{
	std::cout << "BWXML v1.2.0\n"
	"(c) Copyright 2012-2014 hedger\n"
	"(c) Copyright 2014-2017 Mikhail Paulyshka\n"
	"(c) Copyright 2026 Vitaly Orekhov\n"
	<< std::endl;

	CLIOptions options = SetCommandLineArgs(argc, argv);

	std::vector<std::filesystem::path>	paths, valid_paths;
	std::cout << "Collecting files... " ;
	try
	{
		for (const auto& path: options.input)
		{
			std::filesystem::path current = std::filesystem::path(path);
			if (!exists(current))
				std::cout << std::format("Path '{}' is not found or not accessible, skipping", path) << std::endl;
			if (is_directory(current))
				std::copy(
					std::filesystem::recursive_directory_iterator(current, std::filesystem::directory_options::follow_directory_symlink),
					std::filesystem::recursive_directory_iterator(), back_inserter(paths)
				);
			if (is_regular_file(current))
				paths.push_back(current);
		}

		std::copy_if(paths.begin(), paths.end(), std::back_inserter(valid_paths), [](const std::filesystem::path& p) {
			return is_regular_file(p);
		});

		std::filesystem::path destdir = options.output;

		size_t targets = valid_paths.size();
		std::cout << std::format("Found {} file(s), processing to {}", targets, destdir.string()) << std::endl;

		if (valid_paths.empty())
		{
			std::cout << "Nothing to do!" << std::endl;
			return 2;
		}

		std::string commonPrefix =	FindCommonPrefix(valid_paths);
		if (commonPrefix.empty())
			commonPrefix = std::filesystem::path(valid_paths[0]).parent_path().string();

		std::cout << std::format("Starting a pool with {} workers", options.threads) << std::endl << std::endl;
		
		size_t current = 1;
		std::mutex mtxCounter;

		auto workerThread = [&](int num)
		{
			for (size_t i = num; i < targets; i += options.threads)
			{
				int cliWidth = GetCLIWidth();

				// Quirk: if inputs do not share common root, there is a risk of directory tree collision in the output.
				std::filesystem::path filename = valid_paths.at(i).lexically_relative(commonPrefix);
				if (filename.empty())
					filename = valid_paths.at(i).filename();
				
				std::filesystem::path target_path = destdir / filename;

				const std::filesystem::path parent_path = target_path.parent_path();

				if (!parent_path.empty())
				{
					std::error_code ec;
					std::filesystem::create_directories(parent_path, ec);

					if (ec)
						throw std::filesystem::filesystem_error(std::format("Failed to create directory \"{}\"", parent_path.string()), parent_path, ec);
				}

				std::string strTargetPath = target_path.string();

				if (options.verbose)
				{
					std::unique_lock<std::mutex> lockMtx(mtxCounter);
					PrintProgress(current, targets, cliWidth, target_path, options.doPack);
					current++;
					lockMtx.unlock();
				}
				
				try
				{
					convert(valid_paths.at(i).string(), strTargetPath, options.doPack);
					if (options.selfTest)
						convert(strTargetPath, strTargetPath + ".test", !options.doPack);
				}
				catch (const std::exception& e)
				{
					std::unique_lock<std::mutex> lockMtx(mtxCounter);

					if (options.verbose)
						std::cout << std::endl;
					
					std::cerr << "ERROR: " << e.what() << std::endl;
					lockMtx.unlock();
				}
			}
		};

		std::vector<std::jthread> pool;
		for (int i = 0; i < options.threads; ++i)
			pool.emplace_back(workerThread, i);

		pool.clear();
	}

	catch (const std::exception& e)
	{
		std::cerr << "ERROR: " << e.what() << std::endl;
		return -1;
	}

	std::cout << std::endl << "Done." << std::endl;
	return 0;
}
