#pragma once
#include "Object.h"

template <typename T>
class Pool
{
	static_assert(std::is_base_of<Object, T>::value, "T must be derived from Object");

public:
	Pool(int initialSize, ID3D11ShaderResourceView* texture);
	~Pool();

	T* SpawnObject();
	void DespawnObject(T* object);

private:
	std::vector<T*> m_pool;
};

template<typename T>
inline Pool<T>::Pool(int initialSize, ID3D11ShaderResourceView* texture)
{
	m_pool.reserve(initialSize);

	for (int i = 0; i < initialSize; i++)
	{
		m_pool.emplace_back(new T(texture));
	}
}

template<typename T>
inline Pool<T>::~Pool()
{
	for (T* object : m_pool)
	{
		delete object;
		object = nullptr;
	}

	m_pool.clear();
}

template<typename T>
inline T* Pool<T>::SpawnObject()
{
	for (T* object : m_pool)
	{
		if (!object->IsActive())
		{
			object->SetActive(true);
			return object;
		}
	}

	/*T* object = new T();
	m_pool.emplace_back(object);
	object->SetActive(true);
	return object;*/
}

template<typename T>
inline void Pool<T>::DespawnObject(T* object)
{
	object->SetActive(false);
}
