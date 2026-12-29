/*
	String to Map and String to Vector Parse Helpers

	Version 1.0.0

	https://github.com/siddiqsoftware/string2map/
	
	BSD 3-Clause License
	
	Copyright (c) 2003-2020, Abdelkareem Siddiq, Siddiq Software LLC.
	All rights reserved.
	
	Redistribution and use in source and binary forms, with or without
	modification, are permitted provided that the following conditions are met:

	1. Redistributions of source code must retain the above copyright notice, this
	list of conditions and the following disclaimer.

	2. Redistributions in binary form must reproduce the above copyright notice,
	this list of conditions and the following disclaimer in the documentation
	and/or other materials provided with the distribution.

	3. Neither the name of the copyright holder nor the names of its
	contributors may be used to endorse or promote products derived from
	this software without specific prior written permission.

	THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
	AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
	IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
	DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
	FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
	DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
	SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
	CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
	OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
	OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#pragma once

#include <cwchar>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include <map>
#include <unordered_map>
#include <exception>


namespace siddiqsoft::string2map
{
    namespace internal_helpers
    {
        // Only a view source makes src.substr() borrow the original characters.
        template <typename T, typename D>
        concept borrowed_strings = std::is_same_v<T, D> &&
                                   (std::is_same_v<T, std::string_view> || std::is_same_v<T, std::wstring_view>);

        static auto n2w(const std::string& srcStr) -> std::wstring
        {
            if (srcStr.empty()) return {};

            std::mbstate_t state = std::mbstate_t();
            const char*    mbstr = srcStr.c_str();
            std::size_t    len   = std::mbsrtowcs(nullptr, &mbstr, 0, &state);

            // If the length query itself fails, return empty.
            if (len == static_cast<std::size_t>(-1)) return {};

            std::vector<wchar_t> wstr(len + 1);

            if (auto resultLen = std::mbsrtowcs(&wstr[0], &mbstr, wstr.size(), &state);
                resultLen != static_cast<std::size_t>(-1))
                return {wstr.data(), resultLen};
            // Failure
            return {};
        }

        static auto w2n(const std::wstring& srcStr) -> std::string
        {
            if (srcStr.empty()) return {};

            std::mbstate_t state = std::mbstate_t();
            const wchar_t* wstr = srcStr.c_str();
            std::size_t    len  = std::wcsrtombs(nullptr, &wstr, 0, &state);

            // If the length query itself fails, return empty.
            if (len == static_cast<std::size_t>(-1)) return {};

            std::vector<char> mbstr(len + 1);

            if (auto resultLen = std::wcsrtombs(&mbstr[0], &wstr, mbstr.size(), &state);
                resultLen != static_cast<std::size_t>(-1))
                return {mbstr.data(), resultLen};
            // Failure
            return {};
        }
    } // namespace internal_helpers

    // Reject temporary owners before they can implicitly convert to a view.
    template <typename T, typename D = T, typename R = std::map<D, D>, typename Char, typename Traits, typename Alloc>
        requires internal_helpers::borrowed_strings<T, D>
    static R parse(const std::basic_string<Char, Traits, Alloc>&&, const T&, const T&, const T& = T {}) = delete;

    /// @brief Extract key-value pairs from a string or string view.
    /// @tparam T std::string, std::wstring, std::string_view or std::wstring_view
    /// @tparam D Defaults to T. Only owning strings support conversion between narrow and wide characters.
    /// @tparam R Defaults to std::map but you can use std::multimap if you wish to tackle duplicates in the src string or std::unordered_map
    /// @param src For views, keep the underlying buffer alive, at the same address and unchanged
    ///            for the lifetime of all returned keys and values. Changing keys breaks ordering or hashing.
    /// @param keyDelimiter Delimiter for the key portion. Example: ": " or ":" or "="
    /// @param valueDelimiter The "line terminator" delimiter which defines the value. Example: "\r\n".
    /// @param terminalDelimiter The "end of frame" delimiter which defines the section. Stop processing if we encounter this value. Defaults to {}
    /// @return map of key-value elements of given type
    template <typename T, typename D = T, typename R = std::map<D, D>>
    static R parse(const T& src, const T& keyDelimiter, const T& valueDelimiter, const T& terminalDelimiter = T {}) noexcept(false)
    {
        constexpr bool owning = (std::is_same_v<T, std::string> || std::is_same_v<T, std::wstring>) &&
                                (std::is_same_v<D, std::string> || std::is_same_v<D, std::wstring>);
        if constexpr ((owning || internal_helpers::borrowed_strings<T, D>) &&
                      (std::is_same_v<R, std::map<D, D>> || std::is_same_v<R, std::multimap<D, D>> ||
                       std::is_same_v<R, std::unordered_map<D, D>>))
        {
            R resultMap {};

            // Guard: empty source or empty delimiters yield no results.
            if (src.empty() || keyDelimiter.empty() || valueDelimiter.empty()) return resultMap;

            // Limit to the position of the terminalDelimiter.
            size_t posTerminalDelimiter = !terminalDelimiter.empty() ? src.find(terminalDelimiter) : std::string::npos;

            for (size_t keyStart = 0; keyStart < src.length() && keyStart < posTerminalDelimiter;)
            {
                if (auto keyEnd = src.find(keyDelimiter, keyStart);
                    keyEnd != std::string::npos && keyEnd < posTerminalDelimiter)
                {
                    // Found a key
                    T    key      = src.substr(keyStart, keyEnd - keyStart);
                    // Search for value delimiter, but only up to the terminal delimiter boundary.
                    auto valueEnd = src.find(valueDelimiter, keyEnd + keyDelimiter.length());

                    // Clamp valueEnd to the terminal delimiter boundary so we don't read past it.
                    if (valueEnd != std::string::npos && posTerminalDelimiter != std::string::npos &&
                        valueEnd >= posTerminalDelimiter)
                    {
                        valueEnd = std::string::npos;
                    }

                    if (!key.empty())
                    {
                        // Found value (make sure we skip the key delimiter length)
                        T value = src.substr(keyEnd + keyDelimiter.length(),
                                             valueEnd != std::string::npos ? valueEnd - (keyEnd + keyDelimiter.length())
                                                                           : (posTerminalDelimiter != std::string::npos
                                                                                      ? posTerminalDelimiter -
                                                                                                (keyEnd + keyDelimiter.length())
                                                                                      : std::string::npos));

                        // Check if we need transformation
                        if constexpr (std::is_same_v<T, std::string> && std::is_same_v<D, std::wstring>)
                        {
                            // Insert element.. from string to wstring
                            resultMap.insert(std::pair {internal_helpers::n2w(key), internal_helpers::n2w(value)});
                        }
                        else if constexpr (std::is_same_v<T, std::wstring> && std::is_same_v<D, std::string>)
                        {
                            // Insert element.. from wstring to string
                            resultMap.insert(std::pair {internal_helpers::w2n(key), internal_helpers::w2n(value)});
                        }
                        else if constexpr (std::is_same_v<T, D>)
                        {
                            // Transformation not needed; insert element as-is.
                            resultMap.insert(std::pair {key, value});
                        }

                        // Check if we need to advance to next element
                        if (valueEnd != std::string::npos)
                        {
                            // Advance to the next potential element.
                            keyStart = valueEnd + valueDelimiter.length();
                        }
                        else
                        {
                            // Value extends to end of parseable region
                            break;
                        }
                    }
                    else
                    {
                        // Empty key; We must break out of the loop
                        break;
                    }
                }
                else
                {
                    // No key end was located (or it's beyond the terminal delimiter); break
                    break;
                }
            }

            return resultMap;
        }

        throw std::runtime_error("parse() src must be string or wstring");
    }
} // namespace siddiqsoft::string2map
