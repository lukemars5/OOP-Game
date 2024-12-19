#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include "D3DUtil.h"
#include "D3D.h"
#include "WindowUtils.h"
#include "TextureManager.h"

using namespace DirectX::SimpleMath;

SubMesh::~SubMesh()
{
	ReleaseCOM(vertexBuffer);
	ReleaseCOM(indexBuffer);
	numIndices = numVertices = 0;
}

bool SubMesh::Initialise(MyD3D& d3d, const aiScene* scene, const aiMesh* mesh)
{
	const aiVector3D Zero3D(0.0f, 0.0f, 0.0f);

	if (scene->HasMaterials()) // Check that there are textures and materials
	{
		aiMaterial* aimaterial = scene->mMaterials[mesh->mMaterialIndex];
		if (aimaterial->GetTextureCount(aiTextureType_DIFFUSE) > 0) // If there is a diffuse texture
		{
			aiString path;
			if (aimaterial->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS)
			{
				std::string textureName = path.C_Str();
				StripPathAndExtension(textureName);
				material.texture = textureName;
				textureName += ".png";
				material.textureRV = d3d.GetTextureManager()->GetTexture(textureName);
			}
		}
		aiString name;
		aimaterial->Get(AI_MATKEY_NAME, name);
		material.name = name.C_Str();

		aiColor3D diffuse(1, 1, 1), ambient(1, 1, 1), specular(1, 1, 1);
		float power = 1;
		aimaterial->Get(AI_MATKEY_SHININESS_STRENGTH, power);
		aimaterial->Get(AI_MATKEY_COLOR_DIFFUSE, diffuse);
		aimaterial->Get(AI_MATKEY_COLOR_AMBIENT, ambient);
		aimaterial->Get(AI_MATKEY_COLOR_SPECULAR, specular);
		material.gfxData.Set(Vector4(diffuse.r, diffuse.g, diffuse.b, 1), Vector4(ambient.r, ambient.g, ambient.b, 1), Vector4(specular.r, specular.g, specular.b, power));
	}

	assert(mesh->HasFaces());
	numVertices = numIndices = mesh->mNumFaces * 3;

	// Create the Mesh using the vertex count that was read in.
	std::vector<VertexPosNormTex> vertices;
	vertices.insert(vertices.begin(), numVertices, VertexPosNormTex());
	std::vector<unsigned int> indices;
	indices.insert(indices.begin(), numIndices, 0);

	int currentVertex = 0;
	for (int f = 0; f < (int)mesh->mNumFaces; f++)
	{
		for (int i = 0; i < (int)mesh->mFaces[f].mNumIndices; i++)
		{
			int ind = mesh->mFaces[f].mIndices[i];

			const aiVector3D* pos = &(mesh->mVertices[ind]);
			const aiVector3D* norm = &(mesh->mNormals[ind]);
			const aiVector3D* tex = mesh->HasTextureCoords(0) ? &(mesh->mTextureCoords[0][ind]) : &Zero3D;

			vertices[currentVertex].position.x = pos->x;
			vertices[currentVertex].position.y = pos->y;
			vertices[currentVertex].position.z = pos->z;

			vertices[currentVertex].normal.x = norm->x;
			vertices[currentVertex].normal.y = norm->y;
			vertices[currentVertex].normal.z = norm->z;

			vertices[currentVertex].textureCoords.x = tex->x;
			vertices[currentVertex].textureCoords.y = tex->y;

			indices[currentVertex] = currentVertex;

			currentVertex++;
		}
	}

	CreateVertexBuffer(d3d.GetDevice(), sizeof(VertexPosNormTex) * numVertices, &vertices[0], vertexBuffer);
	CreateIndexBuffer(d3d.GetDevice(), sizeof(unsigned int) * numIndices, &indices[0], indexBuffer);

	return true;
}

Mesh::Mesh(const std::string& name) : m_name(name) {}

Mesh::~Mesh()
{
	Release();
}

void Mesh::Release()
{
	for (auto& subMesh : m_subMeshes)
	{
		delete subMesh;
	}
	m_subMeshes.clear();
}

void Mesh::CreateFrom(const VertexPosNormTex verts[], int numVerts, const unsigned int indices[], int numIndices, const Material& mat, int meshStartIndex, int meshNumIndices)
{
	Release();
	SubMesh* p = new SubMesh;
	m_subMeshes.push_back(p);
	p->numIndices = meshNumIndices;
	p->numVertices = numVerts;
	p->material = mat;
	CreateVertexBuffer(WinUtil::Get().GetD3D().GetDevice(), sizeof(VertexPosNormTex) * numVerts, verts, p->vertexBuffer);
	CreateIndexBuffer(WinUtil::Get().GetD3D().GetDevice(), sizeof(unsigned int) * numIndices, indices, p->indexBuffer);
}

void Mesh::CreateFrom(const std::string& fileName, MyD3D& d3d)
{
	std::string path; 
	std::string fstring{ fileName };
	StripPathAndExtension(fstring, &path);
	if (m_name.empty())
	{
		m_name = fstring;
	}

#if defined(DEBUG) | defined(_DEBUG)
	//disable any memory leak checking, this isn't our code!
	int tmp = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);
	_CrtSetDbgFlag(0);
#endif

	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(fileName,
		aiProcess_CalcTangentSpace | // calculate tangents and bitangents if possible
		aiProcess_JoinIdenticalVertices | // join identical vertices/ optimize indexing
		aiProcess_Triangulate | // Ensure all verticies are triangulated (each 3 vertices are triangle)
		aiProcess_ConvertToLeftHanded | // convert everything to D3D left handed space (by default right-handed, for OpenGL)
		aiProcess_SortByPType | // ?
		aiProcess_RemoveRedundantMaterials | // remove redundant materials
		aiProcess_FindDegenerates | // remove degenerated polygons from the import
		aiProcess_FindInvalidData | // detect invalid model data, such as invalid normal vectors
		aiProcess_GenUVCoords | // convert spherical, cylindrical, box and planar mapping to proper UVs
		aiProcess_TransformUVCoords | // preprocess UV transformations (scaling, translation ...)
		aiProcess_FindInstances | // search for instanced meshes and remove them by references to one master
		aiProcess_OptimizeMeshes | // join small meshes, if possible;
		aiProcess_GenSmoothNormals | //if no normals, make them
		0
	);

	if (scene == NULL) // If there is no valid scene it might be using the old model format
	{
		DBOUT("Couldn't load " << fileName);
		assert(false);
		return;
	}

	//turn any checking back on
#if defined(DEBUG) | defined(_DEBUG)
	_CrtSetDbgFlag(tmp);
#endif
	if (scene->HasMeshes())
	{
		for (int i = 0; i < (int)scene->mNumMeshes; i++)
		{
			m_subMeshes.push_back(new SubMesh);
			m_subMeshes.back()->Initialise(d3d, scene, scene->mMeshes[i]);
		}
	}

#if defined(DEBUG) | defined(_DEBUG)
	//disable any memory leak checking, this isn't our code!
	_CrtSetDbgFlag(0);
#endif

	importer.FreeScene();

	//turn any checking back on
#if defined(DEBUG) | defined(_DEBUG)
	_CrtSetDbgFlag(tmp);
#endif
}

// maybe needs to be int
unsigned Mesh::GetNumSubMeshes() const
{
	return m_subMeshes.size();
}

SubMesh& Mesh::GetSubMesh(int idx)
{
	return *m_subMeshes[idx];
}

std::string Mesh::GetName() const
{
	return m_name;
}

MeshManager::~MeshManager()
{
	for (auto& mesh : meshes)
	{
		delete mesh.second;
	}
	meshes.clear();
}

Mesh& MeshManager::CreateMesh(const std::string& name)
{
	Meshes::iterator it = meshes.find(name);
	assert(it == meshes.end());

	Mesh* p = new Mesh(name);
	meshes[name] = p;
	return *p;
}

Mesh& MeshManager::GetMesh(const std::string& name)
{
	Meshes::iterator it = meshes.find(name);
	assert(it != meshes.end());
	return *(*it).second;
}
