--
-- SPDX-FileCopyrightText: (c) 2026 Ring Zero Desenvolvimento de Software LTDA
-- SPDX-License-Identifier: MIT OR GPL-2.0-only
--

local notifier = require("notifier")
local vt = require("linux.vt")
local notify = require("linux.notify")

local test_vc = nil
local test_char = nil
local callback_count = 0
local saved_vc = nil

local function cb(event, vc)
	callback_count = callback_count + 1
	if event == vt.WRITE then
		test_vc = vc
		saved_vc = vc -- retain reference
		test_char = vc:char()

		-- Check fields are readable inside callback
		assert(vc:x() ~= nil, "x position should not be nil")
		assert(vc:y() ~= nil, "y position should not be nil")
		assert(vc:cols() > 0, "cols should be greater than 0")
		assert(vc:rows() > 0, "rows should be greater than 0")
		assert(vc:color() ~= nil, "color should not be nil")
		assert(vc:attrs() ~= nil, "attrs should not be nil")
		assert(vc:italic() == false or vc:italic() == true)
		assert(vc:underline() == false or vc:underline() == true)
		assert(vc:blink() == false or vc:blink() == true)
		assert(vc:reverse() == false or vc:reverse() == true)
	end
	return notify.OK
end

local n = notifier.vterm(cb)

-- First write: trigger first event
local f = io.open("/dev/tty1", "w")
if not f then
	error("could not open /dev/tty1 for writing")
end
f:write("X")
f:flush()

assert(callback_count == 1, "callback count should be 1")
assert(test_char == string.byte("X"), "expected char 'X'")

-- Verify that accessing the retained vc outside the callback raises a clean "vc is not set" error
local ok, err = pcall(function() return saved_vc:char() end)
assert(not ok, "calling method outside callback should fail")
assert(string.find(err, "vc is not set"), "expected error 'vc is not set', got: " .. tostring(err))

-- Second write: trigger second event
f:write("Y")
f:flush()
f:close()

assert(callback_count == 2, "callback count should be 2")
assert(test_char == string.byte("Y"), "expected char 'Y'")

-- Verify that accessing it outside again fails
local ok, err = pcall(function() return saved_vc:char() end)
assert(not ok, "calling method outside callback should fail")
assert(string.find(err, "vc is not set"), "expected error 'vc is not set', got: " .. tostring(err))

n:stop()
