#pragma once

struct MeshManager;
class Model;
class Mesh;

Mesh& BuildQuad(MeshManager& meshManager);

Mesh& BuildPyramid(MeshManager& meshManager);

Mesh& BuildCube(MeshManager& meshManager);

Mesh& BuildSphere(MeshManager& meshManager, int LatLines, int LongLines);
