#pragma once

#include <memory>
#include <string>

namespace Craft
{
	// 전방 선언
	class Shader;
	class Texture;

	class Material
	{
	public:
		Material() = default;
		virtual ~Material() = default;

		// 순수 가상 함수
		virtual void Bind() const = 0;
	};

	// Default 셰이더를 사용하는 머티리얼
	class DefaultMaterial : public Material
	{
	public:
		DefaultMaterial();
		~DefaultMaterial() = default;

		// 필수 가상 함수 구현
		virtual void Bind() const override;

	private:
		// 셰이더
		std::shared_ptr<Shader> shader;
	};

	// TextureMapping 셰이더를 사용하는 머티리얼
	class TextureMappingMaterial : public Material
	{
	public:
		TextureMappingMaterial(const std::string& texturePath);
		TextureMappingMaterial(const std::string& texturePath, const std::string& specularTexturePath);
		TextureMappingMaterial(const std::string& texturePath, const std::string& normalTexturePath, const std::string& specularTexturePath);
		~TextureMappingMaterial();

		// Setter
		void SetSpecularStrength(float newStrength);
		void SetSpecularPower(float newPower);

	private:
		// 필수 가상 함수 구현
		virtual void Bind() const override;

	private:
		// 상수 버퍼 생성 및 업데이트 함수
		void CreateMaterialBuffer();
		void UpdateMaterialBuffer() const;

	private:
		// 셰이더
		std::shared_ptr<Shader> shader;

		// 텍스처
		std::shared_ptr<Texture> texture;			// Base Color
		std::shared_ptr<Texture> normalTexture;		// Noraml Color
		std::shared_ptr<Texture> specularTexture;	// Specular - 정반사의 정도를 조절하는 용도?

		// 스페큘러 적용에 사용할 속성
		float specularStrength = 1.0f;		// 0 ~ 1
		float specularPower = 32.0f;		// 지수로 사용

		// 속성을 전달하는 데 사용할 버퍼 -> [CODEX] D3D가 이런 식으로 구성? 이라는 설명을 들었는데 맞나?
		ID3D11Buffer* materialBuffer = nullptr;
	};
}
