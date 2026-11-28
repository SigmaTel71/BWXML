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

#include <thread>
#include "args.h"

CLIOptions SetCommandLineArgs(int argc, char* argv[])
{
	using namespace args;

	ArgumentParser parser("");
	parser.Prog("bwxml");
	parser.helpParams.usageString = "Usage:";
	parser.helpParams.optionsString = "Options:";
	parser.helpParams.progindent = 0;
	parser.helpParams.flagindent = 2;
	parser.helpParams.helpindent = 35;
	parser.helpParams.width = 100;
	parser.helpParams.addDefault = true;
	parser.helpParams.showValueName = false;
	parser.helpParams.showTerminator = false;

	HelpFlag helpFlag(parser, "HELP", "Show this help page",
					  { 'h', "help" });

	Flag packFlag(parser, "PACK", "Pack files instead of unpacking",
				  { 'p', "pack" },
				  Options::Single);
	Flag verboseFlag(parser, "VERBOSE", "Print information about each file",
					 { 'v', "verbose" },
#ifndef _DEBUG
					 Options::Single);
#else
					 Options::Single | Options::Hidden);
#endif
	Flag selftestFlag(parser, "SELFTEST", "Perform reversed operation on produced files",
					  { 's', "selftest" },
					  Options::Single);
	
	ValueFlag<uint32_t> threadsFlag(parser, "THREADS", "Sets the size of a worker pool (CPU cores count).",
									{ 'j', "threads" },
									std::max(2u, std::jthread::hardware_concurrency()), Options::Single);

//	ValueFlag<int> encryptionKeyFlag(parser, "ENCRYPTIONKEY", "Encryption key",
//									 { 'k', "key"},
//									 10, Options::Single);

	Group inputGroup(parser, "Input files or directories", Group::Validators::AtLeastOne);
	ValueFlagList<std::string, AscendingSet> inputFlag(inputGroup, "INPUT", "Input files or directories via flag",
													   { 'i', "input" });
	PositionalList<std::string, AscendingSet> inputPositional(inputGroup, "INPUT", "Input files or directories positionally");

	ValueFlag<std::string> outputFlag(parser, "OUTPUT", "Directory to output files",
									  { 'o', "output" },
									  "decrypted/", Options::Single);

	try
	{
		parser.ParseCLI(argc, argv);
	}
	catch (const Help&)
	{
		std::cout << parser;
		exit(EXIT_SUCCESS);
	}
	catch (const Error& e)
	{
		std::cerr << e.what() << std::endl << parser;
		exit(EXIT_FAILURE);
	}

	CLIOptions options;
	options.doPack = get(packFlag);
	options.verbose = get(verboseFlag);
	options.selfTest = get(selftestFlag);
	options.threads = get(threadsFlag);

	if (options.threads == 0)
	{
		std::cerr << "Threads count cannot be zero." << std::endl;
		exit(EXIT_FAILURE);
	}

//	options.encryptionKey = get(encryptionKeyFlag);
	options.input = get(inputFlag);
	options.input.merge(get(inputPositional));
	options.output = get(outputFlag);

	return options;
}