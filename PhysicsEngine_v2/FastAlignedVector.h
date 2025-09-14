#pragma once
#include <stdexcept>
#include <corecrt_malloc.h>

template<typename T, int Align>
class FastAlignedVector
{
public:
	FastAlignedVector(int cnt, const T& val);
	FastAlignedVector(int cnt, T&& val);
	FastAlignedVector(int capacity = 1000);
	~FastAlignedVector();
	FastAlignedVector(const FastAlignedVector& other);
	FastAlignedVector(FastAlignedVector&& other);
	FastAlignedVector& operator=(const FastAlignedVector& other);
	FastAlignedVector& operator=(FastAlignedVector&& other);
	void push_back(T&& val);
	void push_back(const T& val);
	void insert(int at, T&& val);
	void insert(int at, const T& val);
	void erase(int at);
	int size() const;
	bool empty() const;
	void clear();
	void resize(int newSize, const T& val);
	void resize(int newSize, T&& val);
	void reserve(int newCapacity);
	T& operator[](int idx);
	T* raw() { return _arr; }
	const T& operator[](int idx) const;
	const T* raw() const { return _arr; }
	T* begin() { return _arr; }
	const T* begin() const { return _arr; }
	T* end() { return _arr + _size; }
	const T* end() const { return _arr + _size; }
private:
	alignas(Align) T* _arr = nullptr;
	int _capacity = 0;
	int _size = 0;
};

template<typename T, int Align>
inline FastAlignedVector<T, Align>::FastAlignedVector(int cnt, const T& val) : _capacity(cnt), _size(cnt)
{
	_arr = reinterpret_cast<T*>(_aligned_malloc(sizeof(T) * _capacity, Align));
	for (int i = 0; i < cnt; ++i)
		std::construct_at(_arr + i, val);
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>::FastAlignedVector(int cnt, T&& val) : _capacity(cnt), _size(cnt)
{
	_arr = reinterpret_cast<T*>(_aligned_malloc(sizeof(T) * _capacity, Align));
	for (int i = 0; i < cnt; ++i)
		std::construct_at(_arr + i, val);
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>::FastAlignedVector(int capacity) : _capacity(capacity)
{
	_arr = reinterpret_cast<T*>(_aligned_malloc(sizeof(T) * _capacity, Align));
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>::~FastAlignedVector()
{
	for (int i = 0; i < _size; ++i)
		std::destroy_at(_arr + i);
	_aligned_free(_arr);
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>::FastAlignedVector(const FastAlignedVector<T, Align>& other) : _capacity(other._capacity), _size(other._size)
{
	_arr = reinterpret_cast<T*>(_aligned_malloc(sizeof(T) * _capacity, Align));
	for (int i = 0; i < _size; ++i)
		std::construct_at(_arr + i, other._arr[i]);
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>::FastAlignedVector(FastAlignedVector<T, Align>&& other) : _arr(other._arr), _capacity(other._capacity), _size(other._size)
{
	other._arr = nullptr;
	other._capacity = other._size = 0;
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>& FastAlignedVector<T, Align>::operator=(const FastAlignedVector<T, Align>& other)
{
	for (int i = 0; i < _size; ++i)
		std::destroy_at(_arr + i);
	_aligned_free(_arr);
	_capacity = other._capacity;
	_size = other._size;
	_arr = reinterpret_cast<T*>(_aligned_malloc(sizeof(T) * _capacity, Align));
	for (int i = 0; i < _size; ++i)
		std::construct_at(_arr + i, other._arr[i]);
	return *this;
}
template<typename T, int Align>
inline FastAlignedVector<T, Align>& FastAlignedVector<T, Align>::operator=(FastAlignedVector<T, Align>&& other)
{
	for (int i = 0; i < _size; ++i)
		std::destroy_at(_arr + i);
	_aligned_free(_arr);
	_capacity = other._capacity;
	_size = other._size;
	_arr = other._arr;
	other._arr = nullptr;
	other._capacity = other._size = 0;
	return *this;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::push_back(T&& val)
{
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	std::construct_at(_arr + _size, std::move(val));
	++_size;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::push_back(const T& val)
{
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	std::construct_at(_arr + _size, val);
	++_size;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::insert(int at, T&& val)
{
	if (at > _size)
		throw std::runtime_error("insert() out of range FastAlignedVector");
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	for (int i = _size - 1; i >= at; --i)
		_arr[i + 1] = std::move(_arr[i]);
	std::construct_at(_arr + at, std::move(val));
	++_size;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::insert(int at, const T& val)
{
	if (at > _size)
		throw std::runtime_error("insert() out of range FastAlignedVector");
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	for (int i = _size - 1; i >= at; --i)
		_arr[i + 1] = std::move(_arr[i]);
	std::construct_at(_arr + at, val);
	++_size;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::erase(int at)
{
	if (at >= _size)
		throw std::runtime_error("erase() out of range FastAlignedVector");
	std::destroy_at(_arr + at);
	for (int i = at; i < _size - 1; ++i)
		_arr[i] = std::move(_arr[i + 1]);
	--_size;
}
template<typename T, int Align>
inline int FastAlignedVector<T, Align>::size() const
{
	return _size;
}
template<typename T, int Align>
inline bool FastAlignedVector<T, Align>::empty() const
{
	return _size == 0;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::clear()
{
	for (int i = 0; i < _size; ++i)
		std::destroy_at(_arr + i);
	_size = 0;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::resize(int newSize, const T& val)
{
	if (newSize > _capacity)
		this->reserve(newSize);
	for (int i = _size; i < newSize; ++i)
		std::construct_at(_arr + i, val);
	_size = newSize;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::resize(int newSize, T&& val)
{
	if (newSize > _capacity)
		this->reserve(newSize);
	for (int i = _size; i < newSize; ++i)
		std::construct_at(_arr + i, val);
	_size = newSize;
}
template<typename T, int Align>
inline void FastAlignedVector<T, Align>::reserve(int newCapacity)
{
	if (newCapacity == 0)
		newCapacity = 2;
	if (_capacity >= newCapacity)
		return;

	T* temp = _arr;
	_arr = reinterpret_cast<T*>(_aligned_malloc(sizeof(T) * newCapacity, Align));
	for (int i = 0; i < _size; ++i)
	{
		std::construct_at(_arr + i, std::move(temp[i]));
		std::destroy_at(temp + i);
	}
	_capacity = newCapacity;
	_aligned_free(temp);
}
template<typename T, int Align>
inline T& FastAlignedVector<T, Align>::operator[](int idx)
{
	if (idx >= _size)
		throw std::runtime_error("operator[] out of range FastAlignedVector");
	return _arr[idx];
}
template<typename T, int Align>
inline const T& FastAlignedVector<T, Align>::operator[](int idx) const
{
	if (idx >= _size)
		throw std::runtime_error("operator[] out of range FastAlignedVector");
	return _arr[idx];
}