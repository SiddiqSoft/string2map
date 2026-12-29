#include <string>
#include <string_view>
#include <iterator>
#include <map>
#include <unordered_map>
#include <utility>

#include "gtest/gtest.h"

#include "../include/siddiqsoft/string2map.hpp"


namespace siddiqsoft::string2map
{
    TEST(string2map, string_string_map)
    {
        using namespace std;

        std::string sampleStr = "Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        // Furthermore, the use of the map means we will not count duplicates.
        auto kvmap = siddiqsoft::string2map::parse<string, string, map<string, string>>(sampleStr, ": "s, "\r\n"s, "\r\n\r\n"s);
        EXPECT_EQ(3, kvmap.size());
    }

    TEST(string2map, string_string_unorderedmap)
    {
        using namespace std;

        std::string sampleStr = "Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        // Furthermore, the use of the map means we will not count duplicates.
        auto kvmap = siddiqsoft::string2map::parse<string, string, unordered_map<string, string>>(
                sampleStr, ": "s, "\r\n"s, "\r\n\r\n"s);
        for (const auto& items : kvmap)
        {
            std::cerr << items.first << ": " << items.second << std::endl;
        }
        EXPECT_EQ(3, kvmap.size());
    }

    TEST(string2map, string_string_map_2)
    {
        using namespace std;

        std::string sampleStr = "tag=networking&order=newest&final=section"s;

        auto kvmap = siddiqsoft::string2map::parse<string, string, map<string, string>>(sampleStr, "="s, "&"s);
        EXPECT_EQ(3, kvmap.size());
    }


    TEST(string2map, wstring_wstring_map)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<wstring>(sampleStr, L": "s, L"\r\n"s, L"\r\n\r\n"s);
        EXPECT_EQ(3, kvmap.size());
    }

    TEST(string2map, wstring_wstring_unorderedmap)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<std::wstring, std::wstring, std::unordered_map<std::wstring, std::wstring>>(
                sampleStr, L": "s, L"\r\n"s, L"\r\n\r\n"s);
        EXPECT_EQ(3, kvmap.size());
        EXPECT_EQ(L"Duplicate", kvmap.at(L"Host"));
    }

    TEST(string2map, wstring_wstring_multimap)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<std::wstring, std::wstring, std::multimap<std::wstring, std::wstring>>(
                sampleStr, L": "s, L"\r\n"s, L"\r\n\r\n"s);
        // We should be able to extract the duplicates as-is.
        EXPECT_EQ(4, kvmap.size());
    }


    TEST(string2map, string_wstring_map)
    {
        using namespace std;

        std::string sampleStr {"Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"};

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<string, wstring, map<wstring, wstring>>(sampleStr, ": "s, "\r\n"s, "\r\n\r\n"s);
        for (const auto& items : kvmap)
        {
            std::wcerr << items.first << L": " << items.second << std::endl;
        }
        EXPECT_EQ(3, kvmap.size());
    }

    TEST(string2map, wstring_string_map)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<wstring, string, map<string, string>>(sampleStr, L": "s, L"\r\n"s, L"\r\n\r\n"s);
        EXPECT_EQ(3, kvmap.size());
    }

    TEST(string2map, wstring_string_unorderedmap)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<std::wstring, std::string, std::unordered_map<std::string, std::string>>(
                sampleStr, L": "s, L"\r\n"s, L"\r\n\r\n"s);
        EXPECT_EQ(3, kvmap.size());
        EXPECT_EQ("Duplicate", kvmap.at("Host"));
    }

    TEST(string2map, wstring_string_multimap)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that we will stop at the \r\n\r\n which means the last section my: body is *NOT* going to be part of the decode!
        auto kvmap = siddiqsoft::string2map::parse<std::wstring, std::string, std::multimap<std::string, std::string>>(
                sampleStr, L": "s, L"\r\n"s, L"\r\n\r\n"s);
        // We should be able to extract the duplicates as-is.
        EXPECT_EQ(4, kvmap.size());
    }

    TEST(string2map, wstring_string_multimap_2)
    {
        using namespace std;

        std::wstring sampleStr = L"Host: Duplicate\r\nHost: Hi\r\nAccept: Something\r\nContent-Length: 8\r\n\r\nmy: body"s;

        // Note that in this case, we will have an odd key: `\r\nmy` will be the final key since we did not specify
        // the terminal case of `\r\n\r\n` therefore causing the parser to continue until it reaches end of string.
        auto kvmap = siddiqsoft::string2map::parse<std::wstring, std::string, std::multimap<std::string, std::string>>(
                sampleStr, L": "s, L"\r\n"s);
        // We should be able to extract the duplicates as-is.
        EXPECT_EQ(5, kvmap.size());
    }


    // ---- Edge case tests ----

    TEST(string2map, edge_empty_source)
    {
        using namespace std;
        // Empty source string should return an empty map.
        std::string src;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_empty_key_delimiter)
    {
        using namespace std;
        // Empty key delimiter should return an empty map (no infinite loop).
        std::string src = "key=value&foo=bar"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, ""s, "&"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_empty_value_delimiter)
    {
        using namespace std;
        // Empty value delimiter should return an empty map (no infinite loop).
        std::string src = "key=value&foo=bar"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, ""s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_single_key_value)
    {
        using namespace std;
        // A single key-value pair with no trailing value delimiter.
        std::string src = "key=value"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s);
        EXPECT_EQ(1, kvmap.size());
        EXPECT_EQ("value", kvmap["key"]);
    }

    TEST(string2map, edge_value_with_empty_content)
    {
        using namespace std;
        // Key with an empty value: "key=&foo=bar"
        std::string src = "key=&foo=bar"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s);
        EXPECT_EQ(2, kvmap.size());
        EXPECT_EQ("", kvmap["key"]);
        EXPECT_EQ("bar", kvmap["foo"]);
    }

    TEST(string2map, edge_trailing_value_delimiter)
    {
        using namespace std;
        // Trailing value delimiter: "key=value&"
        std::string src = "key=value&"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s);
        EXPECT_EQ(1, kvmap.size());
        EXPECT_EQ("value", kvmap["key"]);
    }

    TEST(string2map, edge_no_key_delimiter_found)
    {
        using namespace std;
        // Source has no key delimiter at all.
        std::string src = "nokeydelimiterhere"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_terminal_delimiter_not_found)
    {
        using namespace std;
        // Terminal delimiter is specified but not present in the source — parse entire string.
        std::string src = "key=value&foo=bar"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s, "|||"s);
        EXPECT_EQ(2, kvmap.size());
        EXPECT_EQ("value", kvmap["key"]);
        EXPECT_EQ("bar", kvmap["foo"]);
    }

    TEST(string2map, edge_terminal_at_start)
    {
        using namespace std;
        // Terminal delimiter at the very start — nothing should be parsed.
        std::string src = "\r\n\r\nkey=value"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s, "\r\n\r\n"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_key_delimiter_beyond_terminal)
    {
        using namespace std;
        // Key delimiter exists only after the terminal delimiter — should not be parsed.
        std::string src = "nodelim\r\n\r\nkey=value"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s, "\r\n\r\n"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_value_clamped_at_terminal)
    {
        using namespace std;
        // The last value before the terminal should not bleed past the terminal delimiter.
        // "a: 1\r\nb: 2\r\n\r\nBODY" — with terminal "\r\n\r\n", value of "b" should be "2", not "2\r\n\r\nBODY".
        std::string src = "a: 1\r\nb: 2\r\n\r\nBODY"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, ": "s, "\r\n"s, "\r\n\r\n"s);
        EXPECT_EQ(2, kvmap.size());
        EXPECT_EQ("1", kvmap["a"]);
        EXPECT_EQ("2", kvmap["b"]);
    }

    TEST(string2map, edge_source_is_just_delimiters)
    {
        using namespace std;
        // Source is only delimiters — should produce no entries (empty key).
        std::string src = "=&=&"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, "="s, "&"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_wstring_empty_source)
    {
        using namespace std;
        // Wide string empty source.
        std::wstring src;
        auto         kvmap = siddiqsoft::string2map::parse<wstring>(src, L"="s, L"&"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_wstring_single_pair)
    {
        using namespace std;
        // Wide string single key-value pair.
        std::wstring src = L"key=value"s;
        auto         kvmap = siddiqsoft::string2map::parse<wstring>(src, L"="s, L"&"s);
        EXPECT_EQ(1, kvmap.size());
        EXPECT_EQ(L"value", kvmap[L"key"]);
    }

    TEST(string2map, edge_cross_conversion_empty)
    {
        using namespace std;
        // Cross-type conversion with empty source.
        std::string src;
        auto        kvmap = siddiqsoft::string2map::parse<string, wstring, map<wstring, wstring>>(src, "="s, "&"s);
        EXPECT_TRUE(kvmap.empty());
    }

    TEST(string2map, edge_multiple_terminal_delimiters)
    {
        using namespace std;
        // Multiple terminal delimiters in source — should stop at the FIRST one.
        std::string src = "a: 1\r\n\r\nb: 2\r\n\r\nc: 3"s;
        auto        kvmap = siddiqsoft::string2map::parse<string>(src, ": "s, "\r\n"s, "\r\n\r\n"s);
        EXPECT_EQ(1, kvmap.size());
        EXPECT_EQ("1", kvmap["a"]);
    }

    // ---- Borrowed keys and values ----

    template <typename View, typename Source>
    concept can_borrow = requires { parse<View>(std::declval<Source>(), View {}, View {}); };

    static_assert(can_borrow<std::string_view, std::string&>);
    static_assert(can_borrow<std::wstring_view, const std::wstring&>);
    static_assert(!can_borrow<std::string_view, std::string>);
    static_assert(!can_borrow<std::wstring_view, std::wstring>);
    static_assert(!can_borrow<std::string_view, const std::string>);

    template <typename View, typename Source>
    concept can_borrow_multimap = requires(View delimiter) {
        parse<View, View, std::multimap<View, View>>(std::declval<Source>(), delimiter, delimiter, delimiter);
    };

    static_assert(can_borrow_multimap<std::wstring_view, const std::wstring&>);
    static_assert(!can_borrow_multimap<std::wstring_view, const std::wstring>);

    template <typename View>
    void check_borrowed_maps(View src, View keyDelimiter, View valueDelimiter, View terminal)
    {
        // Both inputs start with "id=>one||id=>two". Check each occurrence's own storage.
        const auto checkEntry = [src](const auto& entry, std::size_t offset) {
            ASSERT_EQ(src.data() + offset, entry.first.data());
            ASSERT_EQ(src.data() + offset + 4, entry.second.data());
            EXPECT_EQ(src.substr(offset, 2), entry.first);
            EXPECT_EQ(src.substr(offset + 4, 3), entry.second);
        };

        const auto ordered = parse(src, keyDelimiter, valueDelimiter, terminal);
        ASSERT_EQ(1u, ordered.size());
        checkEntry(*ordered.begin(), 0);

        const auto hashed = parse<View, View, std::unordered_map<View, View>>(src, keyDelimiter, valueDelimiter, terminal);
        ASSERT_EQ(1u, hashed.size());
        checkEntry(*hashed.begin(), 0);

        const auto all = parse<View, View, std::multimap<View, View>>(src, keyDelimiter, valueDelimiter, terminal);
        ASSERT_EQ(2u, all.size());
        checkEntry(*all.begin(), 0);
        checkEntry(*std::next(all.begin()), 9);
    }

    TEST(string2map, borrowed_string_view_containers)
    {
        using namespace std::literals;

        const std::string storage = "##id=>one||id=>two<end>||other=>body";
        check_borrowed_maps(std::string_view{storage}.substr(2), "=>"sv, "||"sv, "<end>"sv);
    }

    TEST(string2map, borrowed_wstring_view_containers)
    {
        using namespace std::literals;

        const std::wstring storage = L"id=>one||id=>two||||other=>body";
        check_borrowed_maps(std::wstring_view{storage}, L"=>"sv, L"||"sv, L"||||"sv);
    }

    TEST(string2map, borrowed_empty_inputs_and_terminal)
    {
        using namespace std::literals;

        EXPECT_TRUE(parse(""sv, "="sv, "&"sv).empty());
        EXPECT_TRUE(parse("a=1"sv, ""sv, "&"sv).empty());
        EXPECT_TRUE(parse("a=1"sv, "="sv, ""sv).empty());
        EXPECT_TRUE(parse<std::wstring_view>({}, L"=", L"&").empty());
        EXPECT_TRUE(parse<std::wstring_view>(L"=bad&x=1", L"=", L"&").empty());
        EXPECT_TRUE(parse(L"#a=1"sv, L"="sv, L"&"sv, L"#"sv).empty());
        EXPECT_TRUE(parse(L"key#x=1"sv, L"="sv, L"&"sv, L"#"sv).empty());
    }

    TEST(string2map, borrowed_empty_values)
    {
        const std::string src    = "a=&b=two&c=";
        const auto        fields = parse<std::string_view>(src, "=", "&");
        ASSERT_EQ(3u, fields.size());
        EXPECT_TRUE(fields.at("a").empty());
        EXPECT_EQ(src.data() + 2, fields.at("a").data());
        EXPECT_EQ("two", fields.at("b"));
        EXPECT_TRUE(fields.at("c").empty());
        EXPECT_EQ(src.data() + src.size(), fields.at("c").data());
    }

    TEST(string2map, borrowed_bounded_wstring_view)
    {
        using namespace std::literals;

        const std::wstring storage = L"##k=a\0b&ignored=value"s;
        const auto         fields  = parse<std::wstring_view>(std::wstring_view{storage}.substr(2, 5), L"=", L"&");
        ASSERT_EQ(1u, fields.size());
        EXPECT_EQ(storage.data() + 2, fields.begin()->first.data());
        EXPECT_EQ(L"a\0b"sv, fields.at(L"k"));
        EXPECT_EQ(storage.data() + 4, fields.at(L"k").data());
    }

    TEST(string2map, unsupported_view_combinations)
    {
        using namespace std::literals;

        EXPECT_THROW((parse<std::string, std::string_view>("a=1"s, "=", "&")), std::runtime_error);
        EXPECT_THROW((parse<std::string_view, std::string>("a=1"sv, "=", "&")), std::runtime_error);
        EXPECT_THROW((parse<std::string_view, std::wstring_view>("a=1"sv, "=", "&")), std::runtime_error);
        EXPECT_THROW((parse<std::wstring_view, std::string_view>(L"a=1"sv, L"=", L"&")), std::runtime_error);
    }

    TEST(string2map, owning_results_from_temporary_strings)
    {
        using namespace std::literals;

        const auto parseOwned = &parse<std::string>;
        const auto owned      = parseOwned("id=one&id=two"s, "=", "&", "");
        const auto wide       = parse<std::string, std::wstring>("id=one&id=two"s, "=", "&");
        const auto narrow     = parse<std::wstring, std::string>(L"id=one&id=two"s, L"=", L"&");
        EXPECT_EQ("one", owned.at("id"));
        EXPECT_EQ(L"one", wide.at(L"id"));
        EXPECT_EQ("one", narrow.at("id"));
    }

} // namespace siddiqsoft::string2map
