#!/bin/bash
#
# SPDX-FileCopyrightText: (c) 2026 Ring Zero Desenvolvimento de Software LTDA
# SPDX-License-Identifier: MIT OR GPL-2.0-only
#
# Integration test for the vterm notifier and luavc class.
#
# Expected: script runs without Lua error, callback fires and validates
# vc methods, stale references fail gracefully, and no kernel oops/dereferences land in dmesg.
#
# Usage: sudo bash tests/notifier/vterm.sh

SCRIPT="tests/notifier/vterm"

source "$(dirname "$(readlink -f "$0")")/../lib.sh"

cleanup() {
	lunatik stop "$SCRIPT" 2>/dev/null
}
trap cleanup EXIT
cleanup

ktap_header
ktap_plan 2

mark_dmesg

output=$(lunatik run "$SCRIPT" 2>&1)
echo "$output" | grep -qE "\.lua:[0-9]+:" && \
	fail "Lua error during vterm notification test: $output"
ktap_pass "notifier.vterm() runs and passes assertions without Lua error"

oops=$(dmesg_since | grep -E "Oops:|BUG:|kernel BUG at|NULL pointer dereference|general protection" || true)
[ -n "$oops" ] && fail "kernel oops during vterm notification test: ${oops%%$'\n'*}"
ktap_pass "no kernel oops/dereference during vterm notification test"

ktap_totals
