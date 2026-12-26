/*
Legal:
	Version: MPL 1.1
	
	The contents of this file are subject to the Mozilla Public License Version 
	1.1 the "License"; you may not use this file except in compliance with 
	the License. You may obtain a copy of the License at 
	http://www.mozilla.org/MPL/
	
	Software distributed under the License is distributed on an "AS IS" basis,
	WITHOUT WARRANTY OF ANY KIND, either express or implied. See the License
	for the specific language governing rights and limitations under the
	License.
	
	The Original Code is the YSI framework.
	
	The Initial Developer of the Original Code is Alex "Y_Less" Cole.
	Portions created by the Initial Developer are Copyright (c) 2022
	the Initial Developer. All Rights Reserved.

Contributors:
	Y_Less
	koolk
	JoeBullet/Google63
	g_aSlice/Slice
	Misiur
	samphunter
	tianmeta
	maddinat0r
	spacemud
	Crayder
	Dayvison
	Ahmad45123
	Zeex
	irinel1996
	Yiin-
	Chaprnks
	Konstantinos
	Masterchen09
	Southclaws
	PatchwerkQWER
	m0k1
	paulommu
	udan111
	Cheaterman

Thanks:
	JoeBullet/Google63 - Handy arbitrary ASM jump code using SCTRL.
	ZeeX - Very productive conversations.
	koolk - IsPlayerinAreaEx code.
	TheAlpha - Danish translation.
	breadfish - German translation.
	Fireburn - Dutch translation.
	yom - French translation.
	50p - Polish translation.
	Zamaroht - Spanish translation.
	Los - Portuguese translation.
	Dracoblue, sintax, mabako, Xtreme, other coders - Producing other modes for
		me to strive to better.
	Pixels^ - Running XScripters where the idea was born.
	Matite - Pestering me to release it and using it.

Very special thanks to:
	Thiadmer - PAWN, whose limits continue to amaze me!
	Kye/Kalcor - SA:MP.
	SA:MP Team past, present and future - SA:MP.

Optional plugins:
	Gamer_Z - GPS.
	Incognito - Streamer.
	Me - sscanf2, fixes2, Whirlpool.
*/

static stock
	YSI_gsStringise[64];

@test(.group = "y_stringise") y_stringise_basic()
{
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(A "B"));
	ASSERT_SAME(YSI_gsStringise, "\"A `B`\"");
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(f(a, b) == "c"));
	ASSERT_SAME(YSI_gsStringise, "\"f(a, b) == `c`\"");
}

@test(.group = "y_stringise") y_stringise_exclamation()
{
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(a == "b!"));
	ASSERT_SAME(YSI_gsStringise, "\"a == `b!`\"");
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__("a!" != "b!"));
	ASSERT_SAME(YSI_gsStringise, "\"`a!` != `b!`\"");
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(!f("a! b!", c)));
	ASSERT_SAME(YSI_gsStringise, "\"!f(`a! b!`, c)\"");
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__("a!!!" == b));
	ASSERT_SAME(YSI_gsStringise, "\"`a!!!` == b\"");
	// The original problem (#542).
	ASSERT_SAME("Hello world!", "Hello world!");
	ASSERT_DIFF("Hello world!", "Hello world");
	ASSERT(!strcmp("Hello world!", "Hello world!"));
}

@test(.group = "y_stringise") y_stringise_other()
{
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(a == "it's"));
	ASSERT_SAME(YSI_gsStringise, "\"a == `it's`\"");
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(a == "Don't do that!"));
	ASSERT_SAME(YSI_gsStringise, "\"a == `Don't do that!`\"");
	format(YSI_gsStringise, sizeof (YSI_gsStringise), "%s", STRINGISE__(a == "b (c"));
	ASSERT_SAME(YSI_gsStringise, "\"a == `b (c`\"");
}

