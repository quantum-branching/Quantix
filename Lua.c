#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>

int main(char *program) {
	lua_State *L = luaL_newstate();
	luaL_openlibs(L);

	if (luaL_dofile(L, program) != LUA_OK) {
		fprintf(stderr, "Error: %s\n", lua_tostring(L, -1));
		lua_pop(L, 1);
	}

	lua_close(L);
	return 0;
}
