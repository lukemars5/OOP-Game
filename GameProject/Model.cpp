#include <cassert>
#include <SimpleMath.h>

#include "Model.h"
#include "ShaderTypes.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Model& Model::operator=(const Model& m)
{
	mpMesh = m.mpMesh;
	mPosition = m.mPosition;
	mRotation = m.mRotation;
	mScale = m.mScale;
	mOverrideMaterial = m.mOverrideMaterial;
	mUseOverrideMat = m.mUseOverrideMat;
	return *this;
}

void Model::Initialise(Mesh& mesh, const Vector3& position, const Vector3& rotation, const Vector3& scale)
{
	mpMesh = &mesh;
	mPosition = position;
	mRotation = rotation;
	mScale = scale;
}

Vector3 Model::GetPosition() const
{
	return mPosition;
}

Vector3 Model::GetRotation() const
{
	return mRotation;
}

Vector3 Model::GetScale() const
{
	return mScale;
}

void Model::GetWorldMatrix(Matrix& w)
{
	w = Matrix::CreateScale(mScale) * Matrix::CreateRotationX(mRotation.x) *
		Matrix::CreateRotationY(mRotation.y) * Matrix::CreateRotationZ(mRotation.z) *
		Matrix::CreateTranslation(mPosition);
}

Mesh& Model::GetMesh()
{
	assert(mpMesh);
	return *mpMesh;
}

Material* Model::HasOverrideMat()
{
	if (mUseOverrideMat)
	{
		return &mOverrideMaterial;
	}
	return nullptr;
}

void Model::SetOverrideMat(Material* pMat)
{
	if (!pMat)
	{
		mUseOverrideMat = false;
		return;
	}
	mUseOverrideMat = true;
	mOverrideMaterial = *pMat;
}
