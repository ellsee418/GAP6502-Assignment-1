#pragma once
#include <cstdlib>// i am not rewriting malloc 
#include <stdexcept>


//Daniel's Template Library
namespace dtl
{
	template<typename T>
	class vector
	// remember when i said i didnt want to create a templated vector implementation?
	{
	public:
		vector(size_t capacity = 0)
		{ 
			m_array = capacity > 0
				? static_cast<T*>(malloc(capacity * sizeof(T))) : nullptr;
			m_capacity = capacity; 
		}
		~vector() { free(m_array); }

		void Clear() { m_size = 0; }
		void PushBack(T key)
		{
			if (m_size < m_capacity) m_array[m_size++] = key;
			else
			{
				Resize();
				PushBack(key);
			}
		}

		bool RemoveAt(size_t idx)
		{
			// move all elements forward by 1 and reduce size by 1 but keep capacity the same so last element is ignored and push back overwrites last
			if (idx < 0 || idx >= m_size) return false;

			for (size_t i = idx; i < m_size - 1; ++i)
				m_array[i] = m_array[i + 1];

			m_size--;
			return true;
		}

		bool Remove(const T& obj)
		{
			size_t idx = FindIdx(obj);
			return RemoveAt(idx);
		}

		T* Find(const T& obj) const // returns pointer to obj if found, nullptr if not
		{
			for (size_t i = 0; i < m_size; ++i)
				if (m_array[i] == obj) return m_array[i];

			return nullptr;
		}

		int FindIdx(const T& obj) const// returns index of obj if found, -1 if not
		{
			for (size_t i = 0; i < m_size; ++i)
				if (m_array[i] == obj) return i;

			return -1;
		}

		size_t Size() const { return m_size; }
		T operator[](size_t i) const { return m_array[i]; }//  vector[i] -> m_array[i]

	private:
		void Resize()
		{
			(m_capacity == 0) ? m_capacity = 1 : m_capacity *= 2;
			T* newArray = static_cast<T*>(malloc(m_capacity * sizeof(T)));

			for (size_t i = 0; i < m_size; i++)
				newArray[i] = m_array[i];//memmove

			free(m_array);
			m_array = newArray;
		}

		T* m_array = nullptr;
		size_t m_capacity = 0;
		size_t m_size = 0;
	};

	template<typename T>
	class alloc
	{
	public:
		using value_type = T;
		alloc() = default;

		template<typename U>
		alloc(const alloc<U>& t) { };

		bool operator==(const T&) { return true; }
		bool operator!=(const T&) { return false; }

		T* allocate(size_t n)
		{
			return reinterpret_cast<T*>(malloc(sizeof(T) * n));
		}
		void deallocate(T* deleted, size_t size)
		{
			free(deleted);
		}
	};
}


