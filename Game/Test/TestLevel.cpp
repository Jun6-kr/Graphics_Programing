#include "TestLevel.h"
#include "TestActor.h"

#include <Actor/CameraActor.h>
#include <Actor/DirectionalLightActor.h>
#include <Component/CameraMovementComponent.h>
#include <Component/DirectionalLightComponent.h>
#include <Component/StaticMeshComponent.h>
#include <Component/TransformComponent.h>


#include <Graphics/Material.h>
#include <Graphics/StaticMesh.h>
#include <Graphics/ShaderManager.h>
#include <Graphics/TextureManager.h>

#include <Graphics/AssetManager.h>

using namespace Craft;

void TestLevel::Initialized()
{
	Level::Initialized();

	// 리소스 생성
	auto triangle = StaticMesh::CreateTriangleMesh();
	auto quad = StaticMesh::CreateQuadMesh();

	// 하나의 셰이더를 생성해서 노나쓴다.
	//auto defaultShader = Shader::CreateDefaultShader();
	//auto yellowShader = std::make_shared<Shader>(L"Yellow");
	auto defaultShader = ShaderManager::Get().LoadShader(L"Default");
	auto yellowShader = ShaderManager::Get().LoadShader(L"TextureMapping");

	auto defaultMaterial = std::make_shared<TextureMappingMaterial>("Textures/T_Checker.ctexture");
	auto textureMappingMaterial = std::make_shared<TextureMappingMaterial>("Textures/T_Earth_D.ctexture"
																		, "Textures/T_Earth_N.ctexture"
																		, "Textures/T_Earth_S.ctexture");
	textureMappingMaterial->SetSpecularStrength(1.0f);
	//textureMappingMaterial->SetSpecularPower(256.0f);

	// 애셋 로드 테스트
	//auto meshAsset = AssetManager::Get().LoadMesh("Meshes/Sphere.cmesh");
	const auto sphereMesh = StaticMesh::LoadFromFile("Meshes/Sphere.cmesh");

	// 액터 생성
	auto left = SpawnActor<TestActor>();
	left->speed = 60.f;
	left->GetTransform().scale = Vector3::One * 0.4f;
	left->GetTransform().position.x = -0.5f;
	left->GetTransform().rotation.y = 90.0f;

	// 메시 설정
	left->GetComponent<StaticMeshComponent>()->SetStaticMesh(sphereMesh);
	//left->GetComponent<StaticMeshComponent>()->SetShader(defaultShader);
	//left->GetComponent<StaticMeshComponent>()->SetMaterial(defaultMaterial);
	left->GetComponent<StaticMeshComponent>()->SetMaterial(textureMappingMaterial);


	auto right = SpawnActor<TestActor>();
	right->speed = 600.f;
	right->GetTransform().scale = Vector3::One * 0.4f;
	right->GetTransform().position.x = 0.5f;
	right->isZ = true;
	//right->GetTransform().position.z = 1.5f;
	right->GetComponent<StaticMeshComponent>()->SetStaticMesh(quad);
	right->GetComponent<StaticMeshComponent>()->SetMaterial(defaultMaterial);
	//right->GetComponent<StaticMeshComponent>()->SetShader(yellowShader);
	//right->GetComponent<StaticMeshComponent>()->SetTexture(texture);

	auto center = SpawnActor<TestActor>();
	center->GetTransform().scale = Vector3::One * 0.4f;
	center->speed = 10.f;
	center->isZ = true;

	auto centerMeshComponent = center->GetComponent<StaticMeshComponent>();
	centerMeshComponent->SetStaticMesh(quad);
	//rightMeshComponent->SetShader(yellowShader);
	//rightMeshComponent->SetTexture(texture);
	centerMeshComponent->SetMaterial(defaultMaterial);

	auto camera = SpawnActor<CameraActor>();
	camera->AddComponent<CameraMovementComponent>();
	camera->GetTransform().position.z = -3.0f;

	// 방향광 액터 추가
	auto light = SpawnActor<DirectionalLightActor>();
	auto lightComp = light->GetComponent<DirectionalLightComponent>();

	//lightComp->SetColor(Vector3(1.6f, 0.6f, 1.2f));
}
