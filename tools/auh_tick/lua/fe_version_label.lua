-- Appended after fe_loader.lua in the same file. The release string comes from lua_scripts\auh_version.lua, e.g. return "AUH 1.0.5E B12".
-- All Under Heaven: put the mod release (lua_scripts/auh_version.lua, written per build) into the main-menu version label.
-- The engine fills that label with the game build ("v1.6.0 Build 1327.342712") and the box only fits about that much, so the
-- label gets the short release string only and the engine's text moves into the tooltip. Never fails the frontend.
if AddEventCallBack and UIComponent then
	pcall(AddEventCallBack, "UICreated", function(context)
		pcall(function()
			local ok, ver = pcall(require, "lua_scripts.auh_version")
			if not ok or type(ver) ~= "string" or ver == "" then return end
			local p = UIComponent(context.component):Find("version_number")
			if not p then return end
			local c = UIComponent(p)
			local old = ""
			pcall(function() old = c:GetStateText() or "" end)
			if old == ver then return end
			c:SetStateText(ver)
			if old ~= "" then pcall(function() c:SetTooltipText(ver .. " | Attila " .. old, true) end) end
		end)
	end)
end
