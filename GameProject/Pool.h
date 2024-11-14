#pragma once
#include "Unit.h"

template <typename T>
class Pool
{
	static_assert(std::is_base_of<Unit, T>::value, "T must be derived from Unit");

public:
	Pool(int initialSize, ID3D11ShaderResourceView* texture);
	~Pool();

	T* SpawnObject();
	void DespawnObject(T* unit);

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
	for (T* unit : m_pool)
	{
		delete unit;
		unit = nullptr;
	}

	m_pool.clear();
}

template<typename T>
inline T* Pool<T>::SpawnObject()
{
	T* unit;

	for (size_t i = 0; i < m_pool.size(); i++)
	{
		unit = m_pool[i];

		if (!unit->IsActive())
		{
			unit->SetActive(true);
			return unit;
		}
	}

	// Create a new Unit if none are available
	unit = new T(m_texture);
	m_pool.emplace_back(unit);
	unit->SetActive(true);
	return unit;
}

template<typename T>
inline void Pool<T>::DespawnObject(T* unit)
{
	unit->SetActive(false);
}
