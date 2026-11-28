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

#include <iostream>

#include "Base64.h"

#include <base64.hpp>

namespace B64
{
	std::string Encode(const std::string& src)
	{
		return base64::to_base64(src);
	}

	std::string Decode(const std::string& src)
	{
		return base64::from_base64(src);
	}

	bool Is(const std::string& src)
	{
		size_t strsize = src.size();

		if (src.empty() || (strsize % 4) != 0)
			return false;

		// The early hint of padding
		if (src.back() == '=')
		{
			--strsize;
			if (src[src.size() - 2] == '=')
				--strsize;
		}

		for (size_t i = 0; i < strsize; ++i)
		{
			unsigned char needle = src[i];
			if (base64::detail::decode_table_0[needle] >= base64::detail::bad_char)
				return false;
		}

		try
		{
			return Encode(Decode(src)) == src;
		}
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
			return false;
		}
	}
}