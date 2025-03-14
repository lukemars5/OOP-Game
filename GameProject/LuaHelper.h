#pragma once

#include <string>

extern "C"
{
#include <lua.h>
}

class LuaHelper
{
public:
	LuaHelper(const LuaHelper&) = delete;
	LuaHelper& operator=(const LuaHelper&) = delete;
	~LuaHelper();

	static LuaHelper& Get();

	int GetInt(const std::string& key);
	unsigned GetUint(const std::string& key);
	float GetFloat(const std::string& key);

private:
	LuaHelper();

	bool LuaCheck(int id);

	lua_State* m_state;
};