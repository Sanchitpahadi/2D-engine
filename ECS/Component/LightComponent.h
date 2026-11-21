#pragma once

struct LightComponent
{
	glm::vec3 position{ 2.0f, 3.0f, 2.0f };
	glm::vec3 color{ 1.0f, 1.0f, 1.0f };
	float intensity = 1.0f;
};