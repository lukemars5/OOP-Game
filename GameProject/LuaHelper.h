#pragma once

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

	static LuaHelper& Get()
	{
		static LuaHelper instance;
		return instance;
	}

private:
	LuaHelper();

	bool LuaCheck(int id);

	lua_State* m_state;
};