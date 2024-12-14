#pragma once

#include <SimpleMath.h>

#include "ShaderTypes.h"

class Mesh;

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Model
{
public:
	Model& operator=(const Model& m);

	void Initialise(Mesh& mesh, const Vector3& position, const Vector3& rotation, const Vector3& scale);

	Vector3 GetPosition() const;
	Vector3 GetRotation() const;
	Vector3 GetScale() const;
	void GetWorldMatrix(Matrix& w);
	Mesh& GetMesh();
	Material* HasOverrideMat();
	void SetOverrideMat(Material* pMat = nullptr);
private:

	Mesh* mpMesh = nullptr;
	Vector3 mPosition, mScale, mRotation;
	Material mOverrideMaterial;
	bool mUseOverrideMat = false;
};
