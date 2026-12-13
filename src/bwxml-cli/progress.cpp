/*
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

#include <filesystem>
#include <format>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

#include "progress.h"

int GetCLIWidth()
{
#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO csbi{};
	if (!GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
		return 0;
	return csbi.dwSize.X;
#else
	winsize w{};
	if (ioctl(fileno(stdout), TIOCGWINSZ, &w) != 0)
		return 0;
	return w.ws_col;
#endif
}

void PrintProgress(const size_t& current, const size_t& total, const int cliWidth, const std::filesystem::path& target_path, const bool& doPack)
{
	std::string progressTemplate = std::format("[{}/{}] {} XML document", current, total, doPack ? "Packing" : "Unpacking");

	const size_t progressWidth = progressTemplate.size() + 1;
	const size_t maxWidth = cliWidth > 1 ? cliWidth - 1 : 0;

	std::string step = std::format("{} {}", progressTemplate, [&]() -> std::string {
		// Bail out immediately if we can't fit anything
		const size_t spareArea = maxWidth - progressWidth;
		if (maxWidth <= progressWidth || spareArea <= 3)
			return "";

		std::string nameString = target_path.filename().string();

		// Leave only the filename, or crop it as last resort
		if (nameString.size() > spareArea)
			return nameString.replace(0, nameString.size() - spareArea + 3, "...");

		std::string pathString = target_path.parent_path().string();

		// 6 is for ellipsis and at least a file extension
		if (pathString.empty() || spareArea < nameString.size() + 6)
			return nameString;

		// Crop the middle part of the path
		if (target_path.string().size() > spareArea)
		{
			constexpr char pathSep = static_cast<char>(std::filesystem::path::preferred_separator);
			const size_t spareDirArea = spareArea - nameString.size() - 1;
			const size_t start = (spareDirArea - 3) / 2;
			const size_t end = spareDirArea - 3 - start;

			std::string_view pathsv(pathString);

			return std::format("{}...{}{}{}", pathsv.substr(0, start), pathsv.substr(pathString.size() - end),
				pathSep, nameString);
		}

		return target_path.string();
	}());

	std::cout << '\r' << std::string(maxWidth, ' ')
			  << '\r' << step;
}