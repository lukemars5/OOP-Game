#pragma once

#include <vector>
#include <unordered_map>
#include <d3d11.h>
#include <string>

#include "ShaderTypes.h"

struct aiScene;
struct aiMesh;
class MyD3D;

//Part of a vertex/index buffer that uses the samematerial (colour and texture).
struct SubMesh
{
	~SubMesh();

	bool Initialise(MyD3D& d3d, const aiScene* scene, const aiMesh* mesh);

	//buffer data
	ID3D11Buffer* vertexBuffer = nullptr;
	ID3D11Buffer* indexBuffer = nullptr;
	int numIndices = 0;
	int numVertices = 0;

	Material material;
};

/*
A mesh contains all the vertex data for a 3D object
the indices give the triangle order. Where a mesh uses
different materials (colour or textures) it needs to be
rendered on material at a time, so the buffer is split
into different parts.
*/
class Mesh
{
public:
	Mesh(const std::string& name);
	~Mesh();

	void Release();
	void CreateFrom(const VertexPosNormTex verts[], int numVerts, const unsigned int indices[], int numIndices, const Material& mat, int meshStartIndex, int meshNumIndices);
	void CreateFrom(const std::string& fileName, MyD3D& d3d);

	unsigned GetNumSubMeshes() const;
	SubMesh& GetSubMesh(int idx);
	std::string GetName() const;

private:
	Mesh(const Mesh& m) = delete;
	Mesh& operator=(const Mesh& m) = delete;

	std::vector<SubMesh*> m_subMeshes;
	std::string m_name;
};

struct MeshManager
{
	~MeshManager();

	Mesh& CreateMesh(const std::string& name);
	Mesh& GetMesh(const std::string& name);

	typedef std::unordered_map<std::string, Mesh*> Meshes;
	Meshes meshes;
};
