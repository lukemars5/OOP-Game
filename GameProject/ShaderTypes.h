#pragma once

#include <string>
#include <d3d11.h>
#include <SimpleMath.h>

using namespace DirectX::SimpleMath;

// This is what our vertex data will look like
struct VertexPosNormTex
{
	Vector3 Pos;
	Vector3 Norm;
	Vector2 Tex;

	static const D3D11_INPUT_ELEMENT_DESC sVertexDesc[3];
};

// Instead of a colour in each vertex we define a material for a group of primitves (an entire surface)
// We separate these two structs because this bit needs to go to the gpu
struct BasicMaterial
{
	BasicMaterial();
	BasicMaterial(const Vector4& d, const Vector4& a, const Vector4& s);

	void Set(const Vector4& d, const Vector4& a, const Vector4& s);

	Vector4 Diffuse;
	Vector4 Ambient;
	Vector4 Specular; // w = SpecPower
};

// One material per mesh
struct Material
{
	struct TexTrsfm
	{
		Vector2 scale = Vector2(1, 1);
		float angle = 0;
		Vector2 translate = Vector2(0, 0);
	};

	Material();
	Material(const BasicMaterial& mat, ID3D11ShaderResourceView* pTex, TexTrsfm texTrsfm, int _flags, const std::string& _name, const std::string& file);

	void SetBlendFactors(float r, float g, float b, float a);

	BasicMaterial gfxData;	//this is the original material reflection data that gets passed to the shader
	ID3D11ShaderResourceView* pTextureRV;	//handled by effects texture cache so don't release
	TexTrsfm texTrsfm;

	typedef enum
	{
		APPEND_PATH = 1,	//if true then the texture file name is just a name and needs a path pre-appending before use
		TRANSPARENCY = 2,		//use blend factors to force transparency
		LIT = 4,				//reflects light
		ALPHA_TRANSPARENCY = 8,	//use the texture alpha
		CULL = 16,			//remove back facing primitives
		CCW_WINDING = 32,	//counter clockwise winding or clockwise - defines which side is front (for culling)
		WIRE_FRAME = 64		//solid or wireframe?
	} TFlags;

	int flags;
	float blendFactors[4];
	std::string name;			//material names can come from 3DSMax and can be useful for debugging
	std::string texture;		//file name of texture

	static const Material default; //a default set of values to get you started
};

struct Light
{
	Light();

	Vector4 Ambient;		//really there should be one ambient light value per render, but putting in each light can be useful
	Vector4 Diffuse;		//light colour
	Vector4 Specular;		//specular colour component w=nothing
	Vector4 Direction;		//what direction is it going w=nothing
	Vector4 Position;		//where does it originate w=nothing
	Vector4 Attenuation;	//how should amplitude decay with distance w=nothing

	typedef enum
	{
		OFF = 0,		//ignore this light
		DIR = 1,	//directional
		POINT = 2,	//point light
		SPOT = 3	//spot light
	} Type;

	int type{};
	float range{};	//point at which we terminate the light
	float theta{};	//spot light inner and out cone anlges in radians 
	float phi{};
};

//shader variables that don't change within one frame
const int MAX_LIGHTS = 8;
struct GfxParamsPerFrame
{
	Light lights[MAX_LIGHTS];
	Vector4 eyePosW;	//where is the camera? world space
};
static_assert((sizeof(GfxParamsPerFrame) % 16) == 0, "CB size not padded correctly");

//shader variables that don't change within one object
struct GfxParamsPerObj
{
	Matrix world;
	Matrix worldInvT;	//inverse world matrix
	Matrix worldViewProj;
};
static_assert((sizeof(GfxParamsPerObj) % 16) == 0, "CB size not padded correctly");

//shader variables that don't change within an object's sub-mesh
struct GfxParamsPerMesh
{
	Matrix textureTrsfm;	//do we want the texture manipulated (mag, min, scroll, rotate)
	BasicMaterial material;		//this is the basic material reflection data the gpu needs for lighting calcs
};
static_assert((sizeof(GfxParamsPerMesh) % 16) == 0, "CB size not padded correctly");
