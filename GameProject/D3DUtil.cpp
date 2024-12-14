#include <SimpleMath.h>

#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

static float gTime = 0;

float GetClock()
{
	return gTime;
}

void AddSecToClock(float sec)
{
	gTime += sec;
}

void StripPathAndExtension(std::string& fileName, std::string* pPath, std::string* pExt)
{
	if (pPath)
	{
		*pPath = "";
	}
	if (pExt)
	{
		*pExt = "";
	}

	//filename only
	std::string::size_type n = fileName.find_last_of("\\/");
	if (n != std::string::npos)
	{
		if (pPath)
		{
			pPath->append(fileName.c_str(), n + 1);
		}
		fileName.erase(0, n + 1);
	}

	n = fileName.find_last_of(".");
	assert(n != std::string::npos);
	if (pExt)
	{
		*pExt = fileName.substr(n);
	}
	fileName.erase(n, fileName.length());
}

void CreateViewMatrix(Matrix& viewMatrix, const Vector3& position, const Vector3& target, const Vector3& up)
{
	viewMatrix = Matrix::CreateLookAt(position, target, up);
}

void CreateProjectionMatrix(Matrix& projectionMatrix, float fov, float aspectRatio, float nearZ, float farZ)
{
	projectionMatrix = Matrix::CreatePerspectiveFieldOfView(fov, aspectRatio, nearZ, farZ);
}

void CreateVertexBuffer(ID3D11Device& d3dDevice, UINT bufferSize, const void* pSourceData, ID3D11Buffer*& pVB)
{
	D3D11_BUFFER_DESC vbd;
	vbd.Usage = D3D11_USAGE_IMMUTABLE;
	vbd.ByteWidth = bufferSize;
	vbd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vbd.CPUAccessFlags = 0;
	vbd.MiscFlags = 0;
	vbd.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA vinitData;
	ZeroMemory(&vinitData, sizeof(D3D11_SUBRESOURCE_DATA));
	vinitData.pSysMem = pSourceData;
	HR(d3dDevice.CreateBuffer(&vbd, &vinitData, &pVB));
}

void CreateIndexBuffer(ID3D11Device& d3dDevice, UINT bufferSize, const void* pSourceData, ID3D11Buffer*& pIB)
{
	D3D11_BUFFER_DESC ibd;
	ibd.Usage = D3D11_USAGE_IMMUTABLE;
	ibd.ByteWidth = bufferSize;
	ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	ibd.CPUAccessFlags = 0;
	ibd.MiscFlags = 0;
	ibd.StructureByteStride = 0;
	D3D11_SUBRESOURCE_DATA iinitData;
	iinitData.pSysMem = pSourceData;
	HR(d3dDevice.CreateBuffer(&ibd, &iinitData, &pIB));
}

Matrix InverseTranspose(Matrix& matrix)
{
	XMMATRIX A = matrix;
	A.r[3] = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
	XMVECTOR det = XMMatrixDeterminant(A);
	return XMMatrixTranspose(XMMatrixInverse(&det, A));
}

Vector3 Vec4To3(const Vector4& source)
{
	return Vector3(source.x, source.y, source.z);
}

Vector4 Vec3To4(const Vector3& source, float w)
{
	return Vector4(source.x, source.y, source.z, w);
}
