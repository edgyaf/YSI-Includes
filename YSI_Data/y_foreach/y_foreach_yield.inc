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

#if !defined MAX_NESTED_ITERATORS
	#define MAX_NESTED_ITERATORS (8)
#endif

#define YIELD__%0\32;%1; YIELD__%0%1;
#define YIELD__return%0; Iter_YieldReturn(%0);
#define YIELD__break%0; return;

#if YSI_KEYWORD(yield)
	#define yield YIELD__
#endif

// Loops that declare their variable also declare a hidden one, with a destructor.
// The compiler calls that however the loop is left (including `break` and
// `return`), which is the only way to know when the saved state can be released.
#define iteryield%9&_:%3)%9;_:(%9=Iter%9@%0$[_:%2]%9; F@o)&&(I@=-1,Iter_YieldEnter())))?I@:_:F@u:F@l:(F@C:Iter_Func@%0$(),Iter_YieldEnd())?1:_:F@J:F@K:%3$%2$

// No `new`, so nowhere to declare the extra variable.
#define F@J:F@K:_no_itertag:_no_itertag:F@M$%2$ 2;Iter_YieldLoop();
#define F@K:%3$%2$ 2,F@Yield:F@Y@%2=F@Yield:YSI_gYieldID;Iter_YieldLoop(_:F@Y@%2);
#define F@Y@%0\32; F@Y@

#define F@C:%0(,%1) %0(%1)

#if !defined MAX_YIELD_MEMORY
	#define MAX_YIELD_MEMORY (512)
#endif

enum E_ITER_YIELD
{
	E_ITER_YIELD_STACK_START, // Where the pointer was before the loop.
	E_ITER_YIELD_STACK_END,   // Where the pointer was at `yield`.
	E_ITER_YIELD_STACK_SIZE,  // `malloc`ed memory.
	E_ITER_YIELD_HEAP_START,  // Where the pointer was before the loop.
	E_ITER_YIELD_HEAP_END,    // Where the pointer was at `yield`.
	E_ITER_YIELD_HEAP_SIZE,   // `malloc`ed memory.
	E_ITER_YIELD_FIRST,       // First call of a pair to `Iter_YieldLoop`.
	E_ITER_YIELD_FRM,         // The iterator function context.
	E_ITER_YIELD_CIP,         // The iterator function continuation.
	E_ITER_YIELD_FRAME,       // The return frame from `yield`.
	E_ITER_YIELD_RETURN,      // The return address from `yield`.
	// The assembly doesn't use anything after here.
	E_ITER_YIELD_ID,          // Uniquely identifies this run of the loop.
	E_ITER_YIELD_VAR,         // Address of the hidden loop variable.
	E_ITER_YIELD_BASE,        // `YSI_g_sStackPtr` before the loop.
	E_ITER_YIELD_DATA,        // `YSI_g_sStackPtr` after the last `yield`.
	E_ITER_YIELD_TOP,         // The last slot used by the iterator function.
	E_ITER_YIELD_PARENT,      // The iterator function this loop is in.
	bool:E_ITER_YIELD_BODY    // In the loop body, not the iterator function.
}

static stock
	YSI_g_sIteratorStack[MAX_NESTED_ITERATORS][E_ITER_YIELD],
	YSI_g_sStack[MAX_YIELD_MEMORY],
	YSI_g_sStackPtr = 0;

stock
	// The loop that most recently got a value, or ended.
	YSI_gYieldID = 0;

static stock
	// The last slot in use.
	YSI_g_sYieldTop = -1,
	// The slot whose iterator function is currently running.
	YSI_g_sYieldRunning = -1,
	YSI_g_sYieldNextID = 0,
	bool:YSI_g_sYieldFailed = false;

static
	YSI_g_sPtr = 0;
#pragma unused YSI_g_sPtr

/**
 * <library>y_iterate</library>
 * <param name="slot">The slot to get.</param>
 * <remarks>
 *   Point <c>YSI_g_sPtr</c> at the start of a slot.
 * </remarks>
 */

static stock Iter_YieldPoint_(slot)
{
	#emit CONST.alt    YSI_g_sIteratorStack
	#emit LOAD.S.pri   slot
	#emit IDXADDR
	#emit MOVE.alt
	#emit LOAD.I
	#emit ADD
	#emit STOR.pri     YSI_g_sPtr
}

/**
 * <library>y_iterate</library>
 * <param name="slot">The slot to release.</param>
 * <remarks>
 *   Release this slot, and everything after it.
 * </remarks>
 */

static stock Iter_YieldRelease_(slot)
{
	YSI_g_sStackPtr = YSI_g_sIteratorStack[slot][E_ITER_YIELD_BASE];
	YSI_g_sYieldTop = slot - 1;
}

/**
 * <library>y_iterate</library>
 * <param name="stk">The stack pointer at the start of the new loop.</param>
 * <param name="ret">The address of the new loop.</param>
 * <param name="all">Also release loops at the same stack address.</param>
 * <remarks>
 *   Release loops that were left without being cleaned up.  That's those with no
 *   <c>new</c>, and those stopped by a run-time error.  The stack grows down, so
 *   anything that started below the current address has gone.
 * </remarks>
 */

static stock Iter_YieldCollect_(stk, ret, bool:all)
{
	new
		slot = 0,
		running = -1,
		start = 0;
	while (slot <= YSI_g_sYieldTop)
	{
		start = YSI_g_sIteratorStack[slot][E_ITER_YIELD_STACK_START];
		if (start < stk || (start == stk && (all || YSI_g_sIteratorStack[slot][E_ITER_YIELD_RETURN] == ret)))
		{
			Iter_YieldRelease_(slot);
			YSI_g_sYieldRunning = running;
			return;
		}
		if (YSI_g_sIteratorStack[slot][E_ITER_YIELD_BODY])
		{
			// Skip loops within the iterator function.  Their stack is saved, so
			// the addresses are meaningless here.
			slot = YSI_g_sIteratorStack[slot][E_ITER_YIELD_TOP] + 1;
		}
		else
		{
			running = slot++;
		}
	}
}

/**
 * <library>y_iterate</library>
 * <param name="loop">The hidden loop variable.</param>
 * <remarks>
 *   Called by the compiler when a loop is left for any reason.  The address is
 *   checked because <c>inline</c> functions get copies of the variables around
 *   them, and will destroy those copies too.
 * </remarks>
 */

stock operator~(F@Yield:loop[], size)
{
	#pragma unused size
	new
		address = 0;
	#emit LOAD.S.pri   loop
	#emit STOR.S.pri   address
	for (new slot = YSI_g_sYieldTop; slot >= 0; --slot)
	{
		if (YSI_g_sIteratorStack[slot][E_ITER_YIELD_ID] == _:loop[0])
		{
			if (YSI_g_sIteratorStack[slot][E_ITER_YIELD_VAR] == address)
			{
				// The same as `Iter_YieldRelease_`.  DO NOT call any functions
				// from this destructor, that can crash the 3.10.10 compiler.
				YSI_g_sStackPtr = YSI_g_sIteratorStack[slot][E_ITER_YIELD_BASE];
				YSI_g_sYieldTop = slot - 1;
			}
			return;
		}
	}
}

/**
 * <remarks>
 * </remarks>
 */

public OnCodeInit()
{
	#emit CONST.pri    YSI_g_sStack
	#emit STOR.pri     YSI_g_sStackPtr
	
	#if defined Yield_OnCodeInit
		Yield_OnCodeInit();
	#endif
	return 1;
}

#undef OnCodeInit
#define OnCodeInit Yield_OnCodeInit
#if defined Yield_OnCodeInit
	forward Yield_OnCodeInit();
#endif

/**
 * <library>y_iterate</library>
 * <returns>
 *   <c>true</c> if there are no slots left.
 * </returns>
 * <remarks>
 *   Get a new slot, on behalf of <c>Iter_YieldEnter</c>.
 * </remarks>
 */

static stock bool:Iter_YieldAllocate_()
{
	new
		stk = 0,
		ret = 0;
	// Our parent's return address, and the stack after our parent returns.
	#emit LOAD.S.pri   __frame_offset
	#emit ADD.C        __1_cell
	#emit LOAD.I
	#emit STOR.S.pri   ret
	#emit LOAD.S.pri   __frame_offset
	#emit ADD.C        __3_cells
	#emit STOR.S.pri   stk
	Iter_YieldCollect_(stk, ret, false);
	if (YSI_g_sYieldTop + 1 >= MAX_NESTED_ITERATORS)
	{
		Iter_YieldCollect_(stk, ret, true);
		if (YSI_g_sYieldTop + 1 >= MAX_NESTED_ITERATORS)
		{
			YSI_g_sYieldFailed = true;
			return true;
		}
	}
	new
		slot = ++YSI_g_sYieldTop;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_ID] = ++YSI_g_sYieldNextID;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_VAR] = 0;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_BASE] = YSI_g_sStackPtr;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_DATA] = YSI_g_sStackPtr;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_TOP] = slot;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_PARENT] = YSI_g_sYieldRunning;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_BODY] = false;
	YSI_g_sYieldRunning = slot;
	Iter_YieldPoint_(slot);
	return false;
}

/**
 * <library>y_iterate</library>
 * <remarks>
 * </remarks>
 */

stock bool:Iter_YieldEnter()
{
	// This is called as:
	//   
	//   iter_var = (I@ = -1, Iter_YieldEnter() ? I@ : (iter_func(), Iter_YieldEnd()));
	//   
	// (More-or-less, there's an extra conditional to avoid a compiler bug).
	// 
	// This means we can skip ever entering the iterator in error cases.  Better
	// yet, we can use the default iterator value for the fail case!  It is
	// important that the `true` case is the fail case, as the return value may
	// often be a non-zero jump address (i.e. the return address).
	if (Iter_YieldAllocate_())
	{
		Debug_Error("Too many nested `foreach` yield loops.  Increase `MAX_NESTED_ITERATORS`.");
		return true;
	}
	{}
	#emit LOAD.alt     YSI_g_sPtr
	// Blank a load of data.
	#emit ZERO.pri
	#emit FILL         __11_cells
	// Save the stack size after this function ends.
	#emit LCTRL        __stk
	#emit ADD.C        __3_cells
	#emit STOR.I
	#emit XCHG
	#emit ADD.C        __3_cells  // Move on to `E_ITER_YIELD_HEAP_START`.
	#emit XCHG
	// Save the heap size.
	#emit LCTRL        __hea
	#emit STOR.I
	#emit XCHG
	#emit ADD.C        __6_cells // Move on to `E_ITER_YIELD_FRAME`.
	#emit XCHG
	// Load of data already blanked.
	// Store the previous function's frame pointer.
	#emit LOAD.S.pri   __frame_offset
	#emit STOR.I
	#emit XCHG
	#emit ADD.C        __1_cell  // Move on to `E_ITER_YIELD_RETURN`.
	#emit XCHG
	// Store the return address (next instruction to execute).
	#emit LOAD.S.pri   __return_offset
	#emit STOR.I
	return false;
}

/**
 * <library>y_iterate</library>
 * <remarks>
 *   The iterator function has ended, instead of using <c>yield</c>.
 * </remarks>
 */

stock Iter_YieldEnd()
{
	new
		slot = YSI_g_sYieldRunning;
	YSI_g_sYieldRunning = YSI_g_sIteratorStack[slot][E_ITER_YIELD_PARENT];
	YSI_g_sYieldTop = slot;
	YSI_g_sStackPtr = YSI_g_sIteratorStack[slot][E_ITER_YIELD_BASE];
	YSI_gYieldID = YSI_g_sIteratorStack[slot][E_ITER_YIELD_ID];
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_BODY] = true;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_TOP] = slot;
	return 1;
}

static stock
	size_l = 0,
	src_l = 0;

/**
 * <library>y_iterate</library>
 * <param name="id">The loop to find, or <c>0</c> to use the stack.</param>
 * <returns>
 *   The slot used by the loop calling <c>Iter_YieldLoop</c>, or <c>-1</c>.
 * </returns>
 */

static stock Iter_YieldFind_(id)
{
	new
		slot = YSI_g_sYieldTop,
		best = -1,
		stk = 0,
		ret = 0;
	// Our parent's return address, and the stack after our parent returns.  The
	// parent has one parameter.
	#emit LOAD.S.pri   __frame_offset
	#emit ADD.C        __1_cell
	#emit LOAD.I
	#emit STOR.S.pri   ret
	#emit LOAD.S.pri   __frame_offset
	#emit ADD.C        __4_cells
	#emit STOR.S.pri   stk
	if (id)
	{
		while (slot >= 0 && YSI_g_sIteratorStack[slot][E_ITER_YIELD_ID] != id)
		{
			--slot;
		}
		if (slot >= 0)
		{
			// The hidden variable was the last thing put on the stack.
			YSI_g_sIteratorStack[slot][E_ITER_YIELD_VAR] = stk;
		}
		return slot;
	}
	// With no `new` nested loops can start at the same stack address.  The one we
	// want is the closest one before this code.
	while (slot >= 0)
	{
		if (YSI_g_sIteratorStack[slot][E_ITER_YIELD_STACK_START] == stk && YSI_g_sIteratorStack[slot][E_ITER_YIELD_RETURN] < ret)
		{
			if (best == -1 || YSI_g_sIteratorStack[slot][E_ITER_YIELD_RETURN] > YSI_g_sIteratorStack[best][E_ITER_YIELD_RETURN])
			{
				best = slot;
			}
		}
		--slot;
	}
	return best;
}

/**
 * <library>y_iterate</library>
 * <remarks>
 * <p>Because of the strange way we manipulate the stack, this function actually
 * gets called twice as often as you would expect.  Essentially, for this
 * (psudo-)loop:</p>
 *   
 *   <code>
 *   for (new i = iter_func(); Iter_YieldLoop(); )                              <br />
 *   {                                                                          <br />
 *   }
 *   </code>
 *   
 * <p>The loop is entered and <c>iter_func()</c> is called.  This indirectly
 * calls <c>yield</c>, which returns to the call point of that function.  The
 * loop check is then entered and <c>Iter_YieldLoop()</c> is called.  Depending
 * on if <c>yield</c> was actually used, the main loop body is entered.  At the
 * end of that iteration, the loop check is run again and so
 * <c>Iter_YieldLoop()</c> is called again.</p>
 * 
 * <p>This is where it gets wierd!</p>
 * 
 * <p><c>Iter_YieldLoop()</c> does a stack copy and a jump in to the earlier
 * call to <c>iter_func</c>, whose return address is earlier in the code.  When
 * a <c>yield</c> is done again, that return is to the first part of the
 * <c>for</c> loop, which then instantly enters the loop check section and calls
 * <c>Iter_YieldLoop()</c> again (as a side-effect, saving the iterator value in
 * the loop variable).</p>
 * 
 * <p>So for <c>N</c> iterations of the loop, <c>Iter_YieldLoop()</c> is called
 * <c>2N + 1</c> times, and should be made aware of which phase of its calls it
 * is in.</p>
 * 
 * <p>This is, of course, made more complicated by nested loops, but that just
 * means we need to store the state on our own stack.</p>
 * </remarks>
 */

stock bool:Iter_YieldLoop(id = 0)
{
	if (YSI_g_sYieldFailed)
	{
		YSI_g_sYieldFailed = false;
		return false;
	}
	new
		slot = Iter_YieldFind_(id);
	if (slot == -1)
	{
		return false;
	}
	if ((YSI_g_sIteratorStack[slot][E_ITER_YIELD_FIRST] ^= 1))
	{
		// If there is nothing allocated here, we fell out of the iterator
		// function and so the loop is over.
		if (!YSI_g_sIteratorStack[slot][E_ITER_YIELD_STACK_SIZE])
		{
			// Release our stack.
			Iter_YieldRelease_(slot);
			return false;
		}
		// Otherwise, the iterator continued, so the loop should as well.
	}
	else
	{
		// Go back to the state when `yield` was called.
		YSI_g_sYieldTop = YSI_g_sIteratorStack[slot][E_ITER_YIELD_TOP];
		YSI_g_sYieldRunning = slot;
		YSI_g_sStackPtr = YSI_g_sIteratorStack[slot][E_ITER_YIELD_DATA];
		YSI_g_sIteratorStack[slot][E_ITER_YIELD_BODY] = false;
		Iter_YieldPoint_(slot);
		#emit LOAD.pri     YSI_g_sPtr
		#emit ADD.C        __2_cells
		#emit STOR.pri     YSI_g_sPtr
		#emit MOVE.alt
		// Restore the heap.
		#emit CONST.pri    3
		#emit LIDX
		#emit PUSH.pri
		#emit PUSH.pri
		#emit PUSH.C       0
		#emit LOAD.alt     YSI_g_sStackPtr
		#emit SUB.alt
		#emit PUSH.pri
		#emit STOR.pri     YSI_g_sStackPtr
		#emit LOAD.alt     YSI_g_sPtr
		#emit CONST.pri    1
		#emit LIDX
		#emit PUSH.pri
		#emit CONST.pri    2
		#emit LIDX
		#emit SCTRL        __hea
		#emit PUSH.C       __5_cells
		#emit SYSREQ.C     memcpy
		// Restore the stack.
		#emit LOAD.alt     YSI_g_sPtr
		#emit CONST.pri    __minus1
		#emit LIDX
		#emit SCTRL        __stk
		#emit LREF.pri     YSI_g_sPtr // Or ZERO.pri, LIDX
		#emit PUSH.pri
		#emit PUSH.pri
		#emit LOAD.alt     YSI_g_sStackPtr
		#emit SUB.alt
		#emit ZERO.alt
		#emit PUSH.alt
		#emit SREF.alt     YSI_g_sPtr
		#emit PUSH.pri
		#emit STOR.pri     YSI_g_sStackPtr
		#emit LCTRL        __stk
		#emit ADD.C        __4_cells
		#emit PUSH.pri
		#emit PUSH.C       __5_cells
		#emit SYSREQ.C     memcpy
		#emit STACK        __6_cells
		// Jump back in to our earlier function.
		#emit LOAD.alt     YSI_g_sPtr
		#emit CONST.pri    5
		#emit LIDX
		#emit SCTRL        __frm
		#emit CONST.pri    6
		#emit LIDX
		#emit SCTRL        __jit_jump
		#emit SCTRL        __cip
		// Technically, we never return from here, but the compiler can't know!
	}
	return true;
}

/**
 * <library>y_iterate</library>
 * <returns>
 *   <c>false</c> if there isn't enough memory to save the iterator function.
 * </returns>
 * <remarks>
 *   Leave the running iterator function, on behalf of <c>Iter_YieldReturn</c>.
 * </remarks>
 */

static stock bool:Iter_YieldSuspend_()
{
	new
		slot = YSI_g_sYieldRunning,
		size = 0,
		end = 0;
	// The stack after our parent returns.  The parent has one parameter.
	#emit LOAD.S.pri   __frame_offset
	#emit ADD.C        __4_cells
	#emit STOR.S.pri   size
	size = YSI_g_sIteratorStack[slot][E_ITER_YIELD_STACK_START] - size;
	#emit LCTRL        __hea
	#emit STOR.S.pri   end
	size += end - YSI_g_sIteratorStack[slot][E_ITER_YIELD_HEAP_START];
	#emit CONST.pri    YSI_g_sStack
	#emit STOR.S.pri   end
	end += sizeof (YSI_g_sStack) * cellbytes;
	YSI_g_sYieldRunning = YSI_g_sIteratorStack[slot][E_ITER_YIELD_PARENT];
	YSI_gYieldID = YSI_g_sIteratorStack[slot][E_ITER_YIELD_ID];
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_BODY] = true;
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_TOP] = YSI_g_sYieldTop;
	Iter_YieldPoint_(slot);
	if (YSI_g_sStackPtr + size > end)
	{
		Debug_Error("Not enough memory for `yield`.  Increase `MAX_YIELD_MEMORY`.");
		return false;
	}
	YSI_g_sIteratorStack[slot][E_ITER_YIELD_DATA] = YSI_g_sStackPtr + size;
	return true;
}

/**
 * <library>y_iterate</library>
 * <remarks>
 * </remarks>
 */

stock Iter_YieldReturn(value)
{
	const minus5 = -5;
	const minus8 = -8;
	// This does the return through the global scope.
	I@ = value;
	if (YSI_g_sYieldRunning == -1)
	{
		Debug_Error("`yield` used outside a `foreach` loop.");
		return;
	}
	if (Iter_YieldSuspend_())
	{
	#emit LOAD.pri     YSI_g_sPtr
	// Stack (excluding this function and intermediate results).
	#emit ADD.C        __1_cell
	#emit MOVE.alt
	#emit LCTRL        __stk
	#emit ADD.C        __4_cells
	#emit STOR.I
	#emit LREF.alt     YSI_g_sPtr
	#emit SUB.alt
	#emit MOVE.alt
	#emit PUSH.pri
	#emit PUSH.pri
	#emit PUSH.C       0
	#emit LOAD.pri     YSI_g_sPtr
	#emit ADD.C        __2_cells
	#emit XCHG
	#emit STOR.I
	#emit LCTRL        __stk
	#emit ADD.C        __7_cells
	#emit PUSH.pri
	#emit LOAD.alt     YSI_g_sStackPtr
	#emit PUSH.alt
	#emit PUSH.C       __5_cells
	#emit SYSREQ.C     memcpy
	#emit LOAD.pri     YSI_g_sStackPtr
	#emit STACK        __5_cells
	#emit POP.alt
	#emit ADD
	#emit STOR.pri     YSI_g_sStackPtr
	#emit LOAD.pri     YSI_g_sPtr
	#emit ADD.C        __3_cells
	#emit STOR.pri     YSI_g_sPtr
	// Heap.
	#emit ADD.C        __1_cell
	#emit MOVE.alt
	#emit LCTRL        __hea
	#emit STOR.I
	// Using `LCTRL 2` is faster than saving and restoring the value.
	#emit LREF.alt     YSI_g_sPtr
	#emit SUB
	#emit MOVE.alt
	#emit PUSH.pri
	#emit PUSH.pri
	#emit PUSH.C       0
	#emit LOAD.pri     YSI_g_sPtr
	#emit ADD.C        __2_cells
	#emit XCHG
	#emit STOR.I
	#emit LCTRL        __hea
	#emit PUSH.pri
	#emit LOAD.alt     YSI_g_sStackPtr
	#emit PUSH.alt
	#emit PUSH.C       __5_cells
	#emit SYSREQ.C     memcpy
	#emit LOAD.pri     YSI_g_sStackPtr
	#emit STACK        __5_cells
	#emit POP.alt
	#emit ADD
	#emit STOR.pri     YSI_g_sStackPtr
	}
	else
	{
		// Not saved.  The loop will end when it sees this has no size.
		#emit LOAD.pri     YSI_g_sPtr
		#emit ADD.C        __3_cells
		#emit STOR.pri     YSI_g_sPtr
	}
	#emit LOAD.pri     YSI_g_sPtr
	#emit ADD.C        __4_cells
	#emit MOVE.alt
	#emit LOAD.S.pri   __frame_offset
	#emit STOR.I
	// Frame.
	#emit MOVE.pri
	#emit ADD.C        __1_cell
	#emit MOVE.alt
	#emit LOAD.S.pri   __return_offset
	#emit STOR.I
	// Go to the caller.  From this point on, we can't use any stack-local
	// storage, because we just destroyed the stack!
	#emit CONST.pri    1
	#emit LIDX
	#emit SCTRL        __frm
	#emit CONST.pri    minus8
	#emit LIDX
	#emit SCTRL        __stk
	#emit CONST.pri    minus5
	#emit LIDX
	#emit SCTRL        __hea
	#emit CONST.pri    2
	#emit LIDX
	#emit SCTRL        __jit_jump
	#emit SCTRL        __cip
}

/**
 * <library>y_iterate</library>
 * <remarks>
 * </remarks>
 */

stock Iter_NewYield()
{
	
}

