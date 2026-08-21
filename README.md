# Hashtable

A from-scratch hash table implementation in modern C++.

Uses separate chaining for collision resolution and automatically rehashes when the load factor exceeds 0.75.

## Features

- Header-only
- Separate chaining (`std::list` per bucket)
- Automatic rehashing
- Supports `emplace`, `insert`, `erase`, `at`, `operator[]`, `contains`

## Example

```cpp
#include "hashtable.hpp"
#include <string>
#include <iostream>

int main()
{
    hashtable<unsigned int, std::string> table;

    table.emplace(1, "one");
    table.emplace(2, "two");

    std::cout << table.at(1) << '\n'; // one
}
```

## Build

```bash
g++ -std=c++20 main.cpp -o hashtable
```

Or include `hashtable.hpp` in your own project.
