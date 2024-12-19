#include <cassert>
#include <SimpleMath.h>

#include "Model.h"
#include "ShaderTypes.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Model& Model::operator=(const Model& m)
{
	m_mesh = m.m_mesh;
	m_position = m.m_position;
	m_rotation = m.m_rotation;
	m_scale = m.m_scale;
	m_overrideMaterial = m.m_overrideMaterial;
	m_useOverrideMat = m.m_useOverrideMat;
	return *this;
}

void Model::Initialise(Mesh& mesh, const Vector3& position, const Vector3& rotation, const Vector3& scale)
{
	m_mesh = &mesh;
	m_position = position;
	m_rotation = rotation;
	m_scale = scale;
}

Vector3 Model::GetPosition() const
{
	return m_position;
}

Vector3 Model::GetRotation() const
{
	return m_rotation;
}

Vector3 Model::GetScale() const
{
	return m_scale;
}

void Model::GetWorldMatrix(Matrix& w)
{
	w = Matrix::CreateScale(m_scale) * Matrix::CreateRotationX(m_rotation.x) *
		Matrix::CreateRotationY(m_rotation.y) * Matrix::CreateRotationZ(m_rotation.z) *
		Matrix::CreateTranslation(m_position);
}

Mesh& Model::GetMesh()
{
	assert(m_mesh);
	return *m_mesh;
}

Material* Model::HasOverrideMat()
{
	if (m_useOverrideMat)
	{
		return &m_overrideMaterial;
	}
	return nullptr;
}

void Model::SetOverrideMat(Material* pMat)
{
	if (!pMat)
	{
		m_useOverrideMat = false;
		return;
	}
	m_useOverrideMat = true;
	m_overrideMaterial = *pMat;
}
