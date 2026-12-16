-- Appended to the vanilla lua_scripts\fe_script_header.lua in zz_xiyu_r_rules.pack (the vanilla part is not reproduced here).
-- All Under Heaven tick-to-play loader (rel109): lives in this vanilla frontend header so it runs whichever frontend_scripted.lua wins.
-- 天下大同 tick-to-play: load the map patch (auh_tick.dll, Workshop item root) once per frontend load.
-- Finds the item folder from the launcher's used_mods.txt; falls back to the standard Steam layout. Never fails the frontend.
if not rawget(_G, "AUH_TICK_TRIED") then
	rawset(_G, "AUH_TICK_TRIED", true)
	local function auh_find_and_load()
		if not (package and package.loadlib and io and io.open) then print("AUH_TICK no loadlib/io"); return end
		local cands = {}
		local uf = io.open("used_mods.txt", "r")
		if uf then
			for line in uf:lines() do
				local d = line:match('add_working_directory%s+"([^"]+)"')
				if d then cands[#cands + 1] = d .. "/auh_tick.dll" end
			end
			uf:close()
		end
		cands[#cands + 1] = "..\\..\\workshop\\content\\325610\\3854234806\\auh_tick.dll"
		for _, p in ipairs(cands) do
			p = p:gsub("/", "\\")
			local f = io.open(p, "rb")
			if f then
				f:close()
				local fn, err = package.loadlib(p, "luaopen_auh_tick")
				if fn then pcall(fn); print("AUH_TICK loaded " .. p); return end
				print("AUH_TICK load failed " .. p .. " " .. tostring(err))
			end
		end
		print("AUH_TICK auh_tick.dll not found")
	end
	local ok, err = pcall(auh_find_and_load)
	if not ok then print("AUH_TICK error " .. tostring(err)) end
end
