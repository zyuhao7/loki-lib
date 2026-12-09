////////////////////////////////////////////////////////////////////////////////
//
// ThreadLocal test program for The Loki Library
// Copyright (c) 2009 by Richard Sposato
// The copyright on this file is protected under the terms of the MIT license.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
////////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------

#include "ThreadPool.hpp"

#include <loki/ThreadLocal.h>

#include <algorithm>
#include <vector>
#include <sstream>
#include <iostream>

#include <cassert>


#if defined(__sparc__)
    #include <inttypes.h>
#else
    #include <stdint.h>
#endif


// ----------------------------------------------------------------------------

typedef ::std::vector< uintptr_t > IntVector;

static LOKI_THREAD_LOCAL uintptr_t StandaloneStaticValue = 0;

static const unsigned int ThreadCount = 4;

// ----------------------------------------------------------------------------

IntVector & GetIntVector( void )
{
    uintptr_t v = 0;
    static IntVector addresses( ThreadCount, v );
    return addresses;
}

// ----------------------------------------------------------------------------

static bool AllSlotsSetAndDistinct( const IntVector & v )
{
    for ( unsigned int i = 0; i < ThreadCount; ++i )
    {
        if ( v[i] == 0 )
            return false;
    }
    for ( unsigned int i1 = 0; i1 < ThreadCount - 1; ++i1 )
    {
        for ( unsigned int i2 = i1 + 1; i2 < ThreadCount; ++i2 )
        {
            if ( v[ i1 ] == v[ i2 ] )
                return false;
        }
    }
    return true;
}

// ----------------------------------------------------------------------------

static bool RunTwoRounds( Thread::CallFunction function )
{
    IntVector & v = GetIntVector();
    bool okay = true;
    for ( int round = 0; round < 2; ++round )
    {
        ::std::fill( v.begin(), v.end(), uintptr_t( 0 ) );
        {
            ThreadPool pool;
            pool.Create( ThreadCount, function );
            okay = pool.Start() && okay;
            okay = pool.Join() && okay;
        }
        if ( !AllSlotsSetAndDistinct( v ) )
            okay = false;
    }
    return okay;
}

// ----------------------------------------------------------------------------

void * AddToIntVector( void * p )
{
    assert( 0 == StandaloneStaticValue );
    const uintptr_t ii = reinterpret_cast< uintptr_t >( p );
    assert( 0 < ii );
    assert( ii < ThreadCount + 1 );
    StandaloneStaticValue = ii;
    IntVector & v = GetIntVector();
    v[ ii - 1 ] = StandaloneStaticValue;
    assert( ii == StandaloneStaticValue );
    assert( v[ ii - 1 ] == StandaloneStaticValue );
    return nullptr;
}

// ----------------------------------------------------------------------------

bool TestThreadLocalStaticValue( void )
{
    assert( StandaloneStaticValue == 0 );
    const bool okay = RunTwoRounds( &AddToIntVector );
    assert( StandaloneStaticValue == 0 );
    return okay;
}

// ----------------------------------------------------------------------------

uintptr_t & GetFunctionThreadLocalValue( void )
{
    static LOKI_THREAD_LOCAL uintptr_t FunctionStaticValue = 0;
    return FunctionStaticValue;
}

// ----------------------------------------------------------------------------

void * ChangeFunctionStaticValue( void * p )
{
    uintptr_t & thatValue = GetFunctionThreadLocalValue();
    assert( 0 == thatValue );
    const uintptr_t ii = reinterpret_cast< uintptr_t >( p );
    assert( 0 < ii );
    assert( ii < ThreadCount + 1 );
    thatValue = ii + ThreadCount;
    IntVector & v = GetIntVector();
    v[ ii - 1 ] = thatValue + ThreadCount;
    assert( ii + ThreadCount == thatValue );
    assert( v[ ii - 1 ] == thatValue + ThreadCount );
    return nullptr;
}

// ----------------------------------------------------------------------------

bool TestThreadLocalFunctionStaticValue( void )
{
    assert( GetFunctionThreadLocalValue() == 0 );
    const bool okay = RunTwoRounds( &ChangeFunctionStaticValue );
    assert( GetFunctionThreadLocalValue() == 0 );
    return okay;
}

// ----------------------------------------------------------------------------

class ThreadAware
{
public:

    static inline void SetValue( uintptr_t value ) { ClassThreadLocal = value; }

    static inline uintptr_t GetValue( void ) { return ClassThreadLocal; }

private:

    static LOKI_THREAD_LOCAL uintptr_t ClassThreadLocal;

};

LOKI_THREAD_LOCAL uintptr_t ThreadAware::ClassThreadLocal = 0;

// ----------------------------------------------------------------------------

void * ChangeClassStaticValue( void * p )
{
    assert( ThreadAware::GetValue() == 0 );
    const uintptr_t ii = reinterpret_cast< uintptr_t >( p );
    assert( 0 < ii );
    assert( ii < ThreadCount + 1 );
    ThreadAware::SetValue( ii + 2 * ThreadCount );
    IntVector & v = GetIntVector();
    v[ ii - 1 ] = ThreadAware::GetValue();
    assert( v[ ii - 1 ] == ThreadAware::GetValue() );
    assert( ThreadAware::GetValue() == ii + 2 * ThreadCount );
    return nullptr;
}

// ----------------------------------------------------------------------------

bool TestThreadLocalClassStaticValue( void )
{
    assert( ThreadAware::GetValue() == 0 );
    const bool okay = RunTwoRounds( &ChangeClassStaticValue );
    assert( ThreadAware::GetValue() == 0 );
    return okay;
}

// ----------------------------------------------------------------------------
