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
	void DespawnObject(T* gameObject);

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
	for (T* gameObject : m_pool)
	{
		delete gameObject;
		gameObject = nullptr;
	}

	m_pool.clear();
}

template<typename T>
inline T* Pool<T>::SpawnObject()
{
	T* gameObject;

	for (int i = 0; i < m_pool.size(); i++)
	{
		gameObject = m_pool[i];

		if (!gameObject->IsActive())
		{
			gameObject->SetActive(true);
			return gameObject;
		}
	}

	// Create a new GameObject if none are available
	gameObject = new T(m_texture);
	m_pool.emplace_back(gameObject);
	gameObject->SetActive(true);
	return gameObject;
}

template<typename T>
inline void Pool<T>::DespawnObject(T* gameObject)
{
	gameObject->SetActive(false);
}
