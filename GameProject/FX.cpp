#include <cassert>
#include <iostream>
#include <fstream>
#include <SimpleMath.h>
#include <d3d11.h>

#include "FX.h"
#include "D3D.h"
#include "D3DUtil.h"
#include "Model.h"

using namespace DirectX::SimpleMath;

namespace FX
{
	void FX::CreatePixelShader(ID3D11Device& d3dDevice, char* pBuff, unsigned int buffSz, ID3D11PixelShader*& pPS)
	{
		assert(pBuff);
		HR(d3dDevice.CreatePixelShader(pBuff, buffSz, nullptr, &pPS));
		assert(pPS);
	}

	void FX::CreateVertexShader(ID3D11Device& d3dDevice, char* pBuff, unsigned int buffSz, ID3D11VertexShader*& pVS)
	{
		assert(pBuff);
		HR(d3dDevice.CreateVertexShader(pBuff, buffSz, nullptr, &pVS));
		assert(pVS);
	}

	void FX::CreateInputLayout(ID3D11Device& d3dDevice, const D3D11_INPUT_ELEMENT_DESC vdesc[], int numElements, char* pBuff, unsigned int buffSz, ID3D11InputLayout** pLayout)
	{
		assert(pBuff);
		HR(d3dDevice.CreateInputLayout(vdesc, numElements, pBuff, buffSz, pLayout));
	}

	void FX::CreateConstantBuffer(ID3D11Device& d3dDevice, UINT sizeOfBuffer, ID3D11Buffer** pBuffer)
	{
		D3D11_BUFFER_DESC constantBufferDesc;
		ZeroMemory(&constantBufferDesc, sizeof(D3D11_BUFFER_DESC));

		constantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		constantBufferDesc.ByteWidth = sizeOfBuffer;
		constantBufferDesc.CPUAccessFlags = 0;
		constantBufferDesc.Usage = D3D11_USAGE_DEFAULT;

		HR(d3dDevice.CreateBuffer(&constantBufferDesc, nullptr, pBuffer));
	}

	void FX::CheckShaderModel5Supported(ID3D11Device& d3dDevice)
	{
		D3D_FEATURE_LEVEL featureLevel = d3dDevice.GetFeatureLevel();
		bool featureLevelOK = true;
		switch (featureLevel)
		{
		case D3D_FEATURE_LEVEL_11_1:
		case D3D_FEATURE_LEVEL_11_0:
			break;
		default:
			featureLevelOK = false;
		}

		if (!featureLevelOK)
		{
			DBOUT("feature level too low for shader model 5");
			assert(false);
		}
	}

	char* FX::ReadAndAllocate(const std::string& fileName, unsigned int& bytesRead)
	{
		std::ifstream infile;
		infile.open(fileName, std::ios::binary | std::ios::in);
		if (!infile.is_open() || infile.fail())
		{
			DBOUT("failed to open file: " << fileName);
			assert(false);
			return nullptr;
		}

		//read the whole contents
		infile.seekg(0, std::ios::end);
		std::streampos size = infile.tellg();
		if (size > INT_MAX || size <= 0)
		{
			DBOUT("failed to get size of file: " << fileName);
			assert(false);
		}
		char* pBuff = new char[(int)size];
		infile.seekg(0, std::ios::beg);
		infile.read(pBuff, size);
		if (infile.fail())
		{
			DBOUT("failed to read file: " << fileName);
			assert(false);
		}
		infile.close();
		bytesRead = (int)size;
		return pBuff;
	}

	void FX::CreateRasterStates(ID3D11Device& d3dDevice, ID3D11RasterizerState* pStates[RasterType::MAX_STATES])
	{
		D3D11_RASTERIZER_DESC desc;
		ZeroMemory(&desc, sizeof(D3D11_RASTERIZER_DESC));
		desc.FrontCounterClockwise = true;
		desc.FillMode = D3D11_FILL_SOLID;
		desc.CullMode = D3D11_CULL_FRONT;
		HR(d3dDevice.CreateRasterizerState(&desc, &pStates[RasterType::CCW_FILLED]));

		desc.FillMode = D3D11_FILL_WIREFRAME;
		HR(d3dDevice.CreateRasterizerState(&desc, &pStates[RasterType::CCW_WIRE]));

		desc.FillMode = D3D11_FILL_SOLID;
		desc.FrontCounterClockwise = false;
		HR(d3dDevice.CreateRasterizerState(&desc, &pStates[RasterType::CW_FILLED]));
		desc.FillMode = D3D11_FILL_WIREFRAME;
		HR(d3dDevice.CreateRasterizerState(&desc, &pStates[RasterType::CW_WIRE]));

		desc.CullMode = D3D11_CULL_NONE;
		desc.FillMode = D3D11_FILL_WIREFRAME;
		HR(d3dDevice.CreateRasterizerState(&desc, &pStates[RasterType::NOCULL_WIRE]));
		desc.CullMode = D3D11_CULL_NONE;
		desc.FillMode = D3D11_FILL_SOLID;
		HR(d3dDevice.CreateRasterizerState(&desc, &pStates[RasterType::NOCULL_FILLED]));
	}

	void FX::CreateSampler(ID3D11Device& d3dDevice, ID3D11SamplerState*& pSampler)
	{
		D3D11_SAMPLER_DESC sampDesc;
		ZeroMemory(&sampDesc, sizeof(sampDesc));
		sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
		sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
		sampDesc.MinLOD = 0;
		sampDesc.MaxLOD = D3D11_FLOAT32_MAX;
		HR(d3dDevice.CreateSamplerState(&sampDesc, &pSampler));
	}

	void FX::CreateTransparentBlendState(ID3D11Device& d3dDevice, ID3D11BlendState*& pTransparent)
	{
		D3D11_BLEND_DESC blendDesc;
		ZeroMemory(&blendDesc, sizeof(blendDesc));

		D3D11_RENDER_TARGET_BLEND_DESC rtbd;
		ZeroMemory(&rtbd, sizeof(rtbd));

		rtbd.BlendEnable = true;
		//rtbd.SrcBlend = D3D11_BLEND_SRC_COLOR;
		//rtbd.DestBlend = D3D11_BLEND_BLEND_FACTOR;
		rtbd.SrcBlend = D3D11_BLEND_BLEND_FACTOR;
		rtbd.DestBlend = D3D11_BLEND_INV_BLEND_FACTOR;
		rtbd.BlendOp = D3D11_BLEND_OP_ADD;

		rtbd.SrcBlendAlpha = D3D11_BLEND_ONE;
		rtbd.DestBlendAlpha = D3D11_BLEND_ZERO;
		rtbd.BlendOpAlpha = D3D11_BLEND_OP_ADD;

		rtbd.RenderTargetWriteMask = D3D10_COLOR_WRITE_ENABLE_ALL;

		blendDesc.AlphaToCoverageEnable = false;
		blendDesc.RenderTarget[0] = rtbd;

		HR(d3dDevice.CreateBlendState(&blendDesc, &pTransparent));
	}

	void FX::CreateAlphaTransparentBlendState(ID3D11Device& d3dDevice, ID3D11BlendState*& pBlend)
	{
		D3D11_BLEND_DESC blendDesc;
		ZeroMemory(&blendDesc, sizeof(blendDesc));

		D3D11_RENDER_TARGET_BLEND_DESC rtbd;
		ZeroMemory(&rtbd, sizeof(rtbd));

		rtbd.BlendEnable = true;
		rtbd.SrcBlend = D3D11_BLEND_SRC_ALPHA;
		rtbd.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		rtbd.BlendOp = D3D11_BLEND_OP_ADD;

		rtbd.SrcBlendAlpha = D3D11_BLEND_ZERO;
		rtbd.DestBlendAlpha = D3D11_BLEND_ZERO;
		rtbd.BlendOpAlpha = D3D11_BLEND_OP_ADD;
		rtbd.RenderTargetWriteMask = D3D10_COLOR_WRITE_ENABLE_ALL;
		blendDesc.RenderTarget[0] = rtbd;
		//rtbd.RenderTargetWriteMask = D3D10_COLOR_WRITE_ENABLE_ALL;

		blendDesc.AlphaToCoverageEnable = false;

		HR(d3dDevice.CreateBlendState(&blendDesc, &pBlend));
	}

	MyFX::MyFX(MyD3D& d3d) : m_d3d(d3d) {}

	MyFX::~MyFX()
	{
		ReleaseCOM(m_vertexShader);
		ReleaseCOM(m_pixelShaderLit);
		ReleaseCOM(m_pixelShaderUnlit);
		ReleaseCOM(m_pixelShaderLitTex);
		ReleaseCOM(m_pixelShaderUnlitTex);
		ReleaseCOM(m_inputLayout);
		ReleaseCOM(m_samplerState);
		ReleaseCOM(m_blendTransparent);
		ReleaseCOM(m_blendAlphaTrans);
		ReleaseConstantBuffers();

		for (int i = 0; i < RasterType::MAX_STATES; ++i)
		{
			ReleaseCOM(m_rasterStates[i]);
		}
	}

	bool MyFX::Initialise()
	{
		CheckShaderModel5Supported(m_d3d.GetDevice());
		CreateSampler(m_d3d.GetDevice(), m_samplerState);
		CreateRasterStates(m_d3d.GetDevice(), m_rasterStates);

		char* pBuff = nullptr;
		unsigned int bytes = 0;
		pBuff = ReadAndAllocate("../bin/data/TextureVS.cso", bytes);
		CreateVertexShader(m_d3d.GetDevice(), pBuff, bytes, m_vertexShader);
		CreateInputLayout(m_d3d.GetDevice(), VertexPosNormTex::sVertexDesc, 3, pBuff, bytes, &m_inputLayout);
		delete[] pBuff;

		pBuff = ReadAndAllocate("../bin/data/PSLitNoTex.cso", bytes);
		CreatePixelShader(m_d3d.GetDevice(), pBuff, bytes, m_pixelShaderLit);
		delete[] pBuff;

		pBuff = ReadAndAllocate("../bin/data/PSUnlitNoTex.cso", bytes);
		CreatePixelShader(m_d3d.GetDevice(), pBuff, bytes, m_pixelShaderUnlit);
		delete[] pBuff;

		pBuff = ReadAndAllocate("../bin/data/PSLitTex.cso", bytes);
		CreatePixelShader(m_d3d.GetDevice(), pBuff, bytes, m_pixelShaderLitTex);
		delete[] pBuff;

		pBuff = ReadAndAllocate("../bin/data/PSUnlitTex.cso", bytes);
		CreatePixelShader(m_d3d.GetDevice(), pBuff, bytes, m_pixelShaderUnlitTex);
		delete[] pBuff;

		CreateConstantBuffers();
		CreateTransparentBlendState(m_d3d.GetDevice(), m_blendTransparent);
		CreateAlphaTransparentBlendState(m_d3d.GetDevice(), m_blendAlphaTrans);

		return true;
	}

	void MyFX::Render(Model& model, Material* pOverrideMat)
	{
		m_d3d.GetDeviceCtx().VSSetShader(m_vertexShader, nullptr, 0);

		Matrix world;
		model.GetWorldMatrix(world);
		SetPerObjConsts(m_d3d.GetDeviceCtx(), world);

		Mesh& mesh = model.GetMesh();
		for (unsigned i = 0; i < mesh.GetNumSubMeshes(); ++i)
		{
			//update material
			SubMesh& subMesh = mesh.GetSubMesh(i);

			m_d3d.InitInputAssembler(m_inputLayout, subMesh.vertexBuffer, sizeof(VertexPosNormTex), subMesh.indexBuffer);
			Material* material;
			if (pOverrideMat)
			{
				material = pOverrideMat;
			}
			else if (model.HasOverrideMat())
			{
				material = model.HasOverrideMat();
			}
			else
			{
				material = &subMesh.material;
			}

			PreRenderObj(*material);
			m_d3d.GetDeviceCtx().DrawIndexed(subMesh.numIndices, 0, 0);
		}

		m_d3d.GetDeviceCtx().OMSetBlendState(0, 0, 0xffffffff);
	}

	Matrix& MyFX::GetProjectionMatrix()
	{
		return m_projectionMatrix;
	}

	Matrix& MyFX::GetViewMatrix()
	{
		return m_viewMatrix;
	}

	void MyFX::SetPerObjConsts(ID3D11DeviceContext& d3dContext, Matrix& world)
	{
		m_gfxPerObject.world = world;
		m_gfxPerObject.worldInvT = InverseTranspose(world);
		m_gfxPerObject.worldViewProj = world * m_viewMatrix * m_projectionMatrix;

		d3dContext.UpdateSubresource(m_gfxPerObject_ptr, 0, nullptr, &m_gfxPerObject, 0, 0);
	}

	void MyFX::SetPerFrameConsts(ID3D11DeviceContext& d3dContext, const Vector3& eyePos)
	{
		m_gfxPerFrame.eyePosW = Vector4(eyePos.x, eyePos.y, eyePos.z, 0);
		d3dContext.UpdateSubresource(m_gfxPerFrame_ptr, 0, nullptr, &m_gfxPerFrame, 0, 0);
	}

	void MyFX::SetupDirectionalLight(int lightIdx, bool enable, const Vector3& direction,
		const Vector3& diffuse, const Vector3& ambient, const Vector3& specular)
	{
		assert(lightIdx >= 0 && lightIdx < 8);
		if (!enable)
		{
			m_gfxPerFrame.lights[lightIdx].type = Light::Type::OFF;
			return;
		}

		Light& l = m_gfxPerFrame.lights[lightIdx];
		l.type = Light::Type::DIR;
		l.diffuse = Vec3To4(diffuse, 0);
		l.ambient = Vec3To4(ambient, 0);
		l.specular = Vec3To4(specular, 0);
		l.direction = Vec3To4(direction, 0);
	}

	void MyFX::SetupPointLight(int lightIdx, bool enable, const Vector3& position,
		const Vector3& diffuse, const Vector3& ambient, const Vector3& specular, float range, float atten1)
	{
		assert(lightIdx >= 0 && lightIdx < 8);
		if (!enable)
		{
			m_gfxPerFrame.lights[lightIdx].type = Light::Type::OFF;
			return;
		}

		Light& l = m_gfxPerFrame.lights[lightIdx];
		l.type = Light::Type::POINT;
		l.diffuse = Vec3To4(diffuse, 0);
		l.ambient = Vec3To4(ambient, 0);
		l.specular = Vec3To4(specular, 0);
		l.position = Vec3To4(position, 0);
		l.attenuation = Vector4(0, atten1, 0, 0);
		l.range = range;
	}

	void MyFX::SetupSpotLight(int lightIdx, bool enable, const Vector3& position, const Vector3& direction,
		const Vector3& diffuse, const Vector3& ambient, const Vector3& specular, float range, float atten1, float innerConeTheta, float outerConePhi)
	{
		assert(lightIdx >= 0 && lightIdx < 8);
		if (!enable)
		{
			m_gfxPerFrame.lights[lightIdx].type = Light::Type::OFF;
			return;
		}

		Light& l = m_gfxPerFrame.lights[lightIdx];
		l.type = Light::Type::SPOT;
		l.diffuse = Vec3To4(diffuse, 0);
		l.ambient = Vec3To4(ambient, 0);
		l.specular = Vec3To4(specular, 0);
		l.position = Vec3To4(position, 0);
		l.direction = Vec3To4(direction, 0);
		l.attenuation = Vector4(0, atten1, 0, 0);
		l.range = range;
		l.theta = innerConeTheta;
		l.phi = outerConePhi;
	}

	void MyFX::CreateConstantBuffers()
	{
		CreateConstantBuffer(m_d3d.GetDevice(), sizeof(GfxParamsPerFrame), &m_gfxPerFrame_ptr);
		CreateConstantBuffer(m_d3d.GetDevice(), sizeof(GfxParamsPerObj), &m_gfxPerObject_ptr);
		CreateConstantBuffer(m_d3d.GetDevice(), sizeof(GfxParamsPerMesh), &m_gfxPerMesh_ptr);
	}

	void MyFX::ReleaseConstantBuffers()
	{
		ReleaseCOM(m_gfxPerFrame_ptr);
		ReleaseCOM(m_gfxPerObject_ptr);
		ReleaseCOM(m_gfxPerMesh_ptr);
	}

	void MyFX::PreRenderObj(Material& mat)
	{
		m_gfxPerMesh.material = mat.gfxData;
		m_gfxPerMesh.textureTrsfm = Matrix::CreateScale(mat.texTransform.scale.x, mat.texTransform.scale.y, 1) *
			Matrix::CreateRotationZ(mat.texTransform.angle) *
			Matrix::CreateTranslation(mat.texTransform.translate.x, mat.texTransform.translate.y, 0);
		ID3D11DeviceContext& dc = m_d3d.GetDeviceCtx();
		dc.UpdateSubresource(m_gfxPerMesh_ptr, 0, nullptr, &m_gfxPerMesh, 0, 0);

		//buffers
		dc.VSSetConstantBuffers(0, 1, &m_gfxPerFrame_ptr);
		dc.VSSetConstantBuffers(1, 1, &m_gfxPerObject_ptr);
		dc.VSSetConstantBuffers(2, 1, &m_gfxPerMesh_ptr);

		dc.PSSetConstantBuffers(0, 1, &m_gfxPerFrame_ptr);
		dc.PSSetConstantBuffers(1, 1, &m_gfxPerObject_ptr);
		dc.PSSetConstantBuffers(2, 1, &m_gfxPerMesh_ptr);

		//select pixel shader to use
		ID3D11PixelShader* p;
		if ((mat.flags & Material::TFlags::LIT) != 0)
		{
			if (mat.textureRV)
				p = m_pixelShaderLitTex;
			else
				p = m_pixelShaderLit;
		}
		else
		{
			if (mat.textureRV)
				p = m_pixelShaderUnlitTex;
			else
				p = m_pixelShaderUnlit;
		}
		//do we have a texture
		if (mat.textureRV)
		{
			dc.PSSetSamplers(0, 1, &m_samplerState);
			dc.PSSetShaderResources(0, 1, &mat.textureRV);
		}
		dc.PSSetShader(p, nullptr, 0);

		//how is it blended?
		if ((mat.flags & Material::TFlags::TRANSPARENCY) != 0)
			dc.OMSetBlendState(m_blendTransparent, mat.blendFactors, 0xffffffff);
		else if ((mat.flags & Material::TFlags::ALPHA_TRANSPARENCY) != 0)
		{
			float b[] = { 1, 1, 1, 1 };
			dc.OMSetBlendState(m_blendAlphaTrans, b, 0xffffffff);
		}

		//should we cull?
		if ((mat.flags & Material::TFlags::CULL) == 0)
			if ((mat.flags & Material::TFlags::WIRE_FRAME) != 0)
				dc.RSSetState(m_rasterStates[RasterType::NOCULL_WIRE]);
			else
				dc.RSSetState(m_rasterStates[RasterType::NOCULL_FILLED]);
		else if ((mat.flags & Material::TFlags::CCW_WINDING) != 0)
			if ((mat.flags & Material::TFlags::WIRE_FRAME) != 0)
				dc.RSSetState(m_rasterStates[RasterType::CW_WIRE]);
			else
				dc.RSSetState(m_rasterStates[RasterType::CW_FILLED]);
		else
			if ((mat.flags & Material::TFlags::WIRE_FRAME) != 0)
				dc.RSSetState(m_rasterStates[RasterType::CCW_WIRE]);
			else
				dc.RSSetState(m_rasterStates[RasterType::CCW_FILLED]);

		dc.OMSetDepthStencilState(nullptr, 1);
	}
}
