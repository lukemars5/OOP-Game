#pragma once

#include <string>
#include <SimpleMath.h>

extern "C"
{
#include <lua.h>
}

class LuaHelper
{
public:
	LuaHelper(const LuaHelper&) = delete;
	LuaHelper& operator=(const LuaHelper&) = delete;

	static LuaHelper& Get();

	int GetInt(const std::string& key);
	unsigned GetUint(const std::string& key);
	float GetFloat(const std::string& key);
	std::string GetString(const std::string& key);
	DirectX::SimpleMath::Vector2 GetVector2(const std::string& key);
	DirectX::SimpleMath::Vector2 GetVector2Int(const std::string& key);
	float CallRandomNumber(float min, float max);
	float CallDeg2Rad(float angle);
	DirectX::SimpleMath::Vector2 CallAngleToVector2(float angle);
	DirectX::SimpleMath::Vector2 CallRandomPosition(bool isInsideWindow);

private:
	LuaHelper();

	bool LuaCheck(int id);

	lua_State* m_state;
};
