# string2map and string2vector

[![Build Status](https://dev.azure.com/siddiqsoft/siddiqsoft/_apis/build/status/SiddiqSoft.string2map?branchName=main)](https://dev.azure.com/siddiqsoft/siddiqsoft/_build/latest?definitionId=3&branchName=main)
![](https://img.shields.io/nuget/v/SiddiqSoft.string2map)
![](https://img.shields.io/github/v/tag/SiddiqSoft/string2map)
![](https://img.shields.io/azure-devops/tests/siddiqsoft/siddiqsoft/3)
![](https://img.shields.io/azure-devops/coverage/siddiqsoft/siddiqsoft/3)

Simple C++23 library to aid in the parsing of HTTP headers into a STL map-type container.

> **Breaking change!**
>
> We're switching from minimum C++17 to C++23 as the build system mandate.

## Objective

Convert the input string with the specified delimiters into a map of key-value pairs with the given input:
- Source text in `std::string`, `std::wstring`, `std::string_view` or `std::wstring_view`
- Key delimiter (example: `: `, `:`, `=`, `= `)
- Value delimiter (end of the key-value pair element, example: CRLF)
- Keys and values that own their text or borrow it from the source
- Destination container type: `map`, `multimap`, `unordered_map`.


## API

```cpp
namespace siddiqsoft::string2map
{
    template <typename T, typename D = T, typename R = std::map<D, D>>
    R parse(const T& src, const T& keyDelimiter, const T& valueDelimiter, const T& terminalDelimiter = T{}) noexcept(false);
}
```

typename | Type      | Comment
---------|-----------|--------------
`T`      | `string`, `wstring`, `string_view`, `wstring_view` | Source type
`D`      | Defaults to `T` | Owning strings can convert between `string` and `wstring`. Views require `D` to match `T`.
`R`      | `map`, `unordered_map`, `multimap` | Both keys and values have type `D`

`map` and `unordered_map` keep the first value for each key. `multimap` keeps every occurrence. An empty source, key delimiter or value delimiter yields an empty container. An empty value is valid. An empty key stops parsing.

The first terminal delimiter marks the end of the input section. Avoid a key delimiter that straddles this boundary. The parser checks only where the key delimiter starts, so a match that extends across the boundary can include text past the terminal in the value.

```cpp
namespace siddiqsoft::string2vector
{
    template <typename T>
    std::vector<T> parse(const T& src, const T& delimiters);
}
```

typename | Type      | Comment
---------|-----------|--------------
`T`      | `string`, `wstring`, `string_view`, `wstring_view` | Source and token type

### Borrowing the source text

Choose `parse<std::string_view>` or `parse<std::wstring_view>` to borrow the text. You can also let the compiler deduce `T` by passing views for the source and all delimiters. Each key and value is a slice of the original buffer. The container still allocates storage for its entries.

```cpp
#include "siddiqsoft/string2map.hpp"

using View = std::string_view;
const std::string headers = "Host: first\r\nHost: second\r\n\r\nBody: ignored";
const auto first = siddiqsoft::string2map::parse<View>(headers, ": ", "\r\n", "\r\n\r\n");
const auto all = siddiqsoft::string2map::parse<View, View, std::multimap<View, View>>(
    headers, ": ", "\r\n", "\r\n\r\n");

const std::wstring query = L"tag=networking&order=newest";
const auto params = siddiqsoft::string2map::parse<std::wstring_view>(query, L"=", L"&");
```

Mixing owning and view template arguments for `T` and `D` or requesting a different character type for a view throws `std::runtime_error`.

**Keep the source buffer alive, at the same address and unchanged** until the container and all copies of its views are gone. Moving, reallocating or destroying the source can leave dangling views. Editing key text can break map ordering or hash lookups. Use owning results if the source might change or expire.

`string2map` rejects a temporary `std::string` or `std::wstring` passed directly as the source for view results. It cannot check the lifetime behind a pointer or a view you construct yourself. For a slice of an owning string, use `std::string_view{headers}.substr(offset)`. Calling `headers.substr(offset)` creates a temporary string.

The existing `string2vector::parse<std::string_view>` and `parse<std::wstring_view>` also borrow their tokens. The same lifetime rules apply. The vector parser accepts temporary strings, so always supply stable storage. It treats the delimiter argument as a set of characters.


## Usage

Get it from [nuget](https://www.nuget.org/packages/string2map/) or you can submodule it.

```cpp
#include <string>
#include <map>

#include "siddiqsoft/string2map.hpp"
#include "siddiqsoft/string2vector.hpp"

TEST(parse, Test_string2map)
{
    std::string sampleStr{ "Host: duplicate\r\n"
                    "Host: hostname.com\r\n"
                    "Content-Type: text\r\n"
                    "Content-Length: 99\r\n\r\n" };

    auto kvmap = siddiqsoft::string2map::parse<std::string, std::wstring>(
        sampleStr, ": ", "\r\n", "\r\n\r\n");

    // We expect only 3 items even though there is a duplicate key in the source string.
    // The std::map container ensures unique keys.
    EXPECT_EQ(3, kvmap.size());
}


TEST(parse, Test_string2vector)
{
    std::string sampleStr{ "/a/b/c/d" };

    auto kv = siddiqsoft::string2vector::parse<std::string>(sampleStr, "/");

    EXPECT_EQ(4, kv.size());
}

```

<small align="right">

&copy; 2020 Siddiq Software LLC. All rights reserved. Refer to [LICENSE](LICENSE).

</small>
