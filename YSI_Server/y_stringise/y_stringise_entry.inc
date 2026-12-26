#if defined _INC_y_stringise
	#endinput
#endif
#define _INC_y_stringise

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

#define SZB_:%9```%0(%1)%2``` SZB_:%9```%0\40;%1\41;%2```
#define SZQ_:%9```%0"%1"%2``` SZQ_:%9```%0\96;%1\96;%2```

// `SZQ_` looks for the end of a string by scanning from just after the opening
// `"`, but the pre-processor skips anything that looks like another string, or
// an open bracket, while scanning.  So the end of `"Hello!"` is missed because
// `!"` is the start of a packed string.  Replace those characters first.  These
// must match the closing `"` as well, or the rest of the text is scanned as if
// the strings and the code between them were swapped.
//
//   `SZI_` - "a!"
//   `SZJ_` - "a!b!"
//   `SZK_` - "a!b!c!"
//   `SZD_` - "a'b!"
//   `SZA_` - "a'b"
//   `SZO_` - "a(b"
//
#define SZI_:%9```%0"%1!"%2``` SZI_:%9```%0\96;%1\33;\96;%2```
#define SZJ_:%9```%0"%1!%2!"%3``` SZJ_:%9```%0\96;%1\33;%2\33;\96;%3```
#define SZK_:%9```%0"%1!%2!%3!"%4``` SZK_:%9```%0\96;%1\33;%2\33;%3\33;\96;%4```
#define SZD_:%9```%0"%1'%2!"%3``` SZD_:%9```%0\96;%1\39;%2\33;\96;%3```
#define SZA_:%9```%0"%1'%2"%3``` SZA_:%9```%0\96;%1\39;%2\96;%3```
#define SZO_:%9```%0"%1(%2"%3``` SZO_:%9```%0\96;%1\40;%2\96;%3```

#define SZP_:%9```%0!%2``` SZP_:%9```%0\33;%2```
#define SZC_:%9```%0,%2``` SZC_:%9```%0\44;%2```
#define SZN_:%9```%0:%2``` SZN_:%9```%0\58;%2```
#define SZE_:%9```%0``` "\"%0\""

#define STRINGISE__(%0) (_:SZB_:SZP_:SZI_:SZJ_:SZK_:SZD_:SZA_:SZO_:SZQ_:SZC_:SZN_:SZE_:```%0```)
#define STRINGIZE__ STRINGISE__

