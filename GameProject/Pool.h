#pragma once
#include "GameObject.h"

template <typename T>
class Pool
{
	static_assert(std::is_base_of<GameObject, T>::value, "T must be derived from GameObject");

public:
	Pool(int initialSize, ID3D11ShaderResourceView* texture);
	~Pool();

	T* SpawnObject();
	void DespawnObject(T* object);

private:
	std::vector<T*> m_pool;
	ID3D11ShaderResourceView* m_texture{ nullptr };
};

template<typename T>
inline Pool<T>::Pool(int initialSize, ID3D11ShaderResourceView* texture) : m_texture(texture)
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
	T* object;

	for (int i = 0; i < m_pool.size(); i++)
	{
		object = m_pool[i];

		if (!object->IsActive())
		{
			object->SetActive(true);
			return object;
		}
	}

	// Create a new object if none are available
	object = new T(m_texture);
	m_pool.emplace_back(object);
	object->SetActive(true);
	return object;
}

template<typename T>
inline void Pool<T>::DespawnObject(T* object)
{
	object->SetActive(false);
}
