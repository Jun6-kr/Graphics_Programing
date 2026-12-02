#pragma once

#include <Component/Component.h>
#include <Math/Vector3.h>


namespace Craft
{
	class LightComponent : public Component
	{
	public:
		LightComponent() = default;
		virtual ~LightComponent() = default;

		inline Vector3 GetColor() const { return color; }
		inline float GetIntensity() const { return intensity; }

		inline void SetColor(const Vector3& newColor) { color = newColor; }
		inline void SetIntensity(const float newIntensity) { intensity = newIntensity; }

	protected:
		// 빛 색상
		Vector3 color = Vector3::One;

		// 빛 세기 (0 ~ 1)
		float intensity = 1.0f;
	};
}

