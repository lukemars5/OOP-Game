#pragma once

#include <SimpleMath.h>

#include "ShaderTypes.h"

class Mesh;

class Model
{
public:
	Model& operator=(const Model& m);

	void Initialise(Mesh& mesh, const DirectX::SimpleMath::Vector3& position, const DirectX::SimpleMath::Vector3& rotation, const DirectX::SimpleMath::Vector3& scale);

	DirectX::SimpleMath::Vector3 GetPosition() const;
	DirectX::SimpleMath::Vector3 GetRotation() const;
	DirectX::SimpleMath::Vector3 GetScale() const;
	void GetWorldMatrix(DirectX::SimpleMath::Matrix& w);
	Mesh& GetMesh();
	Material* HasOverrideMat();
	void SetOverrideMat(Material* pMat = nullptr);
private:

	Mesh* mpMesh = nullptr;
	DirectX::SimpleMath::Vector3 mPosition, mScale, mRotation;
	Material mOverrideMaterial;
	bool mUseOverrideMat = false;
};
