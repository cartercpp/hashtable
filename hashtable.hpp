#pragma once

#include <stdexcept>
#include <initializer_list>
#include <vector>
#include <list>
#include <utility>
#include <algorithm>
#include <iterator>
#include <cstddef>

template <std::unsigned_integral KeyType,
	typename ValueType>
class hashtable
{
public:

	using pair_type
		= std::pair<KeyType, ValueType>;

	//CONSTRUCTORS & STUFF

	hashtable() noexcept
		: m_buckets(1), m_size(0)
	{
	}

	explicit hashtable(std::size_t capacity) noexcept
		: m_buckets(std::max<std::size_t>(capacity, 1)),
		m_size(0)
	{
	}

	hashtable(std::initializer_list<pair_type> data)
		: m_buckets(data.size()), m_size(0)
	{
		for (const auto& [key, value] : data)
			emplace(key, value);
	}

	//METHODS & STUFF

	constexpr std::size_t size() const noexcept
	{
		return m_size;
	}

	constexpr bool empty() const noexcept
	{
		return m_size == 0;
	}

	bool contains(KeyType key) const noexcept
	{
		try
		{
			[[maybe_unused]] const auto temp
				= find(key);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}

	void emplace(KeyType key, const ValueType& value)
		noexcept
	{
		try
		{
			auto iter = find(key);
			iter->second = value;
		}
		catch (...)
		{
			auto& listRef = m_buckets[get_index(key)];
			listRef.emplace_back(key, value);
			++m_size;
			rehash_if_necessary();
		}
	}

	void insert(const pair_type& p) noexcept
	{
		try
		{
			auto iter = find(p.first);
			iter->second = p.second;
		}
		catch (...)
		{
			auto& listRef = m_buckets[get_index(p.first)];
			listRef.push_back(p);
			++m_size;
			rehash_if_necessary();
		}
	}

	void erase(KeyType key) noexcept
	{
		auto& listRef = m_buckets[get_index(key)];
		const auto iter = std::find_if(listRef.begin(),
			listRef.end(), [key](const auto& p) {
				return p.first == key;
			});

		if (iter != listRef.end())
		{
			listRef.erase(iter);
			--m_size;
		}
	}

	void clear()
	{
		for (auto& listRef : m_buckets)
			listRef.clear();

		m_size = 0;
	}

	ValueType& operator[](KeyType key) noexcept
	{
		try
		{
			auto iter = find(key);
			return iter->second;
		}
		catch (...)
		{
			auto& listRef = m_buckets[get_index(key)];
			listRef.emplace_back(key, ValueType{});
			return std::prev(listRef.end())->second;
		}
	}

	ValueType& at(KeyType key)
	{
		try
		{
			auto iter = find(key);
			return iter->second;
		}
		catch (...)
		{
			throw std::invalid_argument{
				"Given key doesn't exist "
				"in hashtable"
			};
		}
	}

	const ValueType& at(KeyType key) const
	{
		try
		{
			auto iter = find(key);
			return iter->second;
		}
		catch (...)
		{
			throw std::invalid_argument{
				"Given key doesn't exist "
				"in hashtable"
			};
		}
	}

private:

	constexpr std::size_t get_index(KeyType key)
		const noexcept
	{
		return (1209139121z * key + 12345)
			% m_buckets.size();
	}

	std::list<pair_type>::iterator find(KeyType key)
	{
		auto& listRef = m_buckets[get_index(key)];
		auto iter = std::find_if(listRef.begin(),
			listRef.end(), [key](const auto& p) {
				return p.first == key;
			});

		if (iter == listRef.end())
			throw std::runtime_error{
				"Unable to find key"
			};

		return iter;
	}

	std::list<pair_type>::const_iterator
		find(KeyType key) const
	{
		const auto& listRef = m_buckets[get_index(key)];
		auto iter = std::find_if(listRef.begin(),
			listRef.end(), [key](const auto& p) {
				return p.first == key;
			});

		if (iter == listRef.end())
			throw std::runtime_error{
				"Unable to find key"
			};

		return iter;
	}

	void rehash_if_necessary()
	{
		if (const double loadFactor
			= static_cast<double>(m_size) / m_buckets.size();
			loadFactor >= 0.75)
		{
			hashtable<KeyType, ValueType> newData(
				(m_buckets.size() > 0)
				? (m_buckets.size() * 2) : 1
			);

			for (const auto& listRef : m_buckets)
				for (const pair_type& p : listRef)
					newData.insert(p);

			*this = std::move(newData);
		}
	}

	std::vector<std::list<pair_type>> m_buckets;
	std::size_t m_size;
};