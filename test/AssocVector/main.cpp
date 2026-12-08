////////////////////////////////////////////////////////////////////////////////
// The Loki Library
// Copyright (c) 2011 by Rich Sposato
//
// This code does not accompany the book:
// Alexandrescu, Andrei. "Modern C++ Design: Generic Programming and Design
//     Patterns Applied". Copyright (c) 2001. Addison-Wesley.
// Code covered by the MIT License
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
////////////////////////////////////////////////////////////////////////////////

#include <loki/AssocVector.h>

#include <cassert>

#include <iterator>
#include <string>
#include <utility>
#include <iostream>

using namespace std;

typedef ::std::map< ::std::string, unsigned int > StudentGradeMap;
typedef StudentGradeMap::iterator StudentGradeMapIter;
typedef StudentGradeMap::const_iterator StudentGradeMapCIter;

typedef ::Loki::AssocVector< ::std::string, unsigned int > StudentGrades;
typedef StudentGrades::iterator StudentGradeIter;
typedef StudentGrades::const_iterator StudentGradeCIter;

typedef ::std::pair< ::std::string, unsigned int > GradeInfo;


GradeInfo oneStudent = ::std::make_pair( "Anne", 100 );

GradeInfo noDuplicates[] =
{
    ::std::make_pair( "Anne", 100 ),
    ::std::make_pair( "Bill",  88 ),
    ::std::make_pair( "Clay",  91 ),
    ::std::make_pair( "Dina",  62 ),
    ::std::make_pair( "Evan",  77 ),
    ::std::make_pair( "Fran",  84 ),
    ::std::make_pair( "Greg",  95 )
};


GradeInfo hasDuplicates[] =
{
    ::std::make_pair( "Anne", 100 ),
    ::std::make_pair( "Anne",  73 ),
    ::std::make_pair( "Bill",  88 ),
    ::std::make_pair( "Clay",  91 ),
    ::std::make_pair( "Dina",  62 ),
    ::std::make_pair( "Evan",  77 ),
    ::std::make_pair( "Fran",  74 ),
    ::std::make_pair( "Fran",  84 ),
    ::std::make_pair( "Greg",  95 )
};

// Custom comparator used to prove AssocVector honors its Compare parameter.
// It must expose first_argument_type because AssocVectorCompare reads it.
struct ReverseLess
{
    typedef ::std::string first_argument_type;

    bool operator()( const ::std::string & lhs, const ::std::string & rhs ) const
    {
        return rhs < lhs;
    }
};

typedef ::Loki::AssocVector< ::std::string, unsigned int, ReverseLess > ReverseGrades;

static const unsigned int noDuplicateCount  = ( sizeof(noDuplicates)  / sizeof(noDuplicates[0])  );
static const unsigned int hasDuplicateCount = ( sizeof(hasDuplicates) / sizeof(hasDuplicates[0]) );

// ----------------------------------------------------------------------------

void TestEmptyAssocVector( void )
{
    cout << "Starting TestEmptyAssocVector" << endl;

    StudentGrades grades;
    const StudentGrades & cGrades = grades;
    assert( grades.empty() );
    assert( grades.size() == 0 );
    assert( cGrades.empty() );
    assert( cGrades.size() == 0 );

    StudentGradeIter it1( grades.begin() );
    assert( it1 == grades.end() );

    const StudentGradeIter it2( grades.begin() );
    assert( it2 == grades.end() );
    assert( it2 == it1 );
    assert( it1 == it2 );

    StudentGradeCIter cit1( grades.begin() );
    assert( cit1 == grades.end() );
    assert( cit1 == it1 );
    assert( cit1 == it2 );
    assert( it1 == cit1 );
    assert( it2 == cit1 );

    const StudentGradeCIter cit2( grades.begin() );
    assert( cit2 == grades.end() );
    assert( cit1 == cit2 );
    assert( cit2 == cit1 );
    assert( cit2 == it1 );
    assert( cit2 == it2 );
    assert( it1 == cit2 );
    assert( it2 == cit2 );

    StudentGradeCIter cit3( cGrades.begin() );
    assert( cit3 == cGrades.end() );
    assert( cit3 == it1 );
    assert( cit3 == it2 );
    assert( it1 == cit3 );
    assert( it2 == cit3 );

    const StudentGradeCIter cit4( cGrades.begin() );
    assert( cit4 == cGrades.end() );
    assert( cit1 == cit4 );
    assert( cit4 == cit1 );
    assert( cit4 == it1 );
    assert( cit4 == it2 );
    assert( it1 == cit4 );
    assert( it2 == cit4 );

    cout << "Finished TestEmptyAssocVector" << endl;
}

// ----------------------------------------------------------------------------

void TestAssocVectorCtor( void )
{
    cout << "Starting TestAssocVectorCtor" << endl;

    {
        // This test demonstrates the iterator constructor does not allow any duplicate elements.
        StudentGrades grades1(  noDuplicates,  noDuplicates +  noDuplicateCount );
        StudentGrades grades2( hasDuplicates, hasDuplicates + hasDuplicateCount );
        assert( grades1.size() != 0 );
        assert( grades2.size() != 0 );
        assert( grades1.size() == noDuplicateCount );
        assert( grades2.size() == noDuplicateCount );
        assert( grades1.size() == grades2.size() );
    }

    {
        // This test demonstrates copy construction.
        StudentGrades grades1( noDuplicates, noDuplicates + noDuplicateCount );
        const StudentGrades grades2( grades1 );
        assert( grades1.size() != 0 );
        assert( grades2.size() != 0 );
        assert( grades1.size() == noDuplicateCount );
        assert( grades2.size() == noDuplicateCount );
        assert( grades1.size() == grades2.size() );
        assert( grades1 == grades2 );

        StudentGrades grades3;
        grades3 = grades1;
        assert( grades3.size() != 0 );
        assert( grades3.size() == noDuplicateCount );
        assert( grades3.size() == grades1.size() );
        assert( grades1 == grades3 );
    }

    cout << "Finished TestAssocVectorCtor" << endl;
}

// ----------------------------------------------------------------------------

void TestElementAccess( void )
{
    cout << "Starting TestElementAccess" << endl;

    StudentGrades grades;

    // operator[] inserts a default-constructed mapped value.
    grades[ "Anne" ] = 100;
    assert( grades.size() == 1 );
    assert( grades[ "Anne" ] == 100 );

    // Writing an existing key must not add a second entry.
    grades[ "Anne" ] = 95;
    assert( grades.size() == 1 );
    assert( grades[ "Anne" ] == 95 );

    // A new key gains a value-initialized element.
    unsigned int & grade = grades[ "Bill" ];
    assert( grade == 0 );
    assert( grades.size() == 2 );
    grade = 88;
    assert( grades[ "Bill" ] == 88 );

    // The returned reference aliases the stored element.
    grades[ "Bill" ] += 1;
    assert( grades.find( "Bill" )->second == 89 );

    cout << "Finished TestElementAccess" << endl;
}

// ----------------------------------------------------------------------------

void TestInsert( void )
{
    cout << "Starting TestInsert" << endl;

    StudentGrades grades;
    StudentGradeIter it;

    // Single-element insert of a new key.
    ::std::pair< StudentGradeIter, bool > r1 = grades.insert( ::std::make_pair( ::std::string( "Anne" ), 100u ) );
    assert( r1.second );
    assert( grades.size() == 1 );
    assert( r1.first->first == "Anne" );
    assert( r1.first->second == 100 );

    // Duplicate key is rejected and the old value is preserved.
    ::std::pair< StudentGradeIter, bool > r2 = grades.insert( ::std::make_pair( ::std::string( "Anne" ), 73u ) );
    assert( !r2.second );
    assert( grades.size() == 1 );
    assert( r2.first->second == 100 );

    // Hinted insert at a valid position.
    it = grades.insert( grades.end(), ::std::make_pair( ::std::string( "Bill" ), 88u ) );
    assert( it->first == "Bill" );
    assert( grades.size() == 2 );

    // A wrong hint still inserts correctly (falls back to plain insert).
    it = grades.insert( grades.begin(), ::std::make_pair( ::std::string( "Clay" ), 91u ) );
    assert( it->first == "Clay" );
    assert( grades.size() == 3 );

    // Hinted insert of a duplicate keeps the original value.
    it = grades.insert( grades.begin(), ::std::make_pair( ::std::string( "Bill" ), 50u ) );
    assert( it->second == 88 );
    assert( grades.size() == 3 );

    // Elements stay ordered by key.
    assert( grades.begin()->first == "Anne" );
    assert( ( grades.begin() + 1 )->first == "Bill" );
    assert( ( grades.begin() + 2 )->first == "Clay" );

    // Range insert removes duplicates.
    StudentGrades dupGrades;
    dupGrades.insert( hasDuplicates, hasDuplicates + hasDuplicateCount );
    assert( dupGrades.size() == noDuplicateCount );

    // Range insert into a populated vector keeps the size stable.
    dupGrades.insert( hasDuplicates, hasDuplicates + hasDuplicateCount );
    assert( dupGrades.size() == noDuplicateCount );

    cout << "Finished TestInsert" << endl;
}

// ----------------------------------------------------------------------------

void TestErase( void )
{
    cout << "Starting TestErase" << endl;

    StudentGrades grades( noDuplicates, noDuplicates + noDuplicateCount );

    // erase(key) reports whether an element was removed.
    assert( grades.erase( "Clay" ) == 1 );
    assert( grades.size() == noDuplicateCount - 1 );
    assert( grades.find( "Clay" ) == grades.end() );

    assert( grades.erase( "Zoe" ) == 0 );
    assert( grades.size() == noDuplicateCount - 1 );

    // erase(position)
    grades.erase( grades.find( "Bill" ) );
    assert( grades.find( "Bill" ) == grades.end() );
    assert( grades.size() == noDuplicateCount - 2 );

    // erase(first, last) removes a half-open range.
    StudentGradeIter first = grades.find( "Dina" );
    StudentGradeIter last = grades.find( "Fran" );
    assert( first != grades.end() );
    assert( last != grades.end() );
    grades.erase( first, last );
    assert( grades.find( "Dina" ) == grades.end() );
    assert( grades.find( "Evan" ) == grades.end() );
    assert( grades.find( "Fran" ) != grades.end() );
    assert( grades.size() == 3 );

    // Erasing everything leaves an empty container.
    grades.erase( grades.begin(), grades.end() );
    assert( grades.empty() );

    // The iterator-based overload also works on an empty container.
    grades.erase( grades.begin(), grades.end() );
    assert( grades.empty() );

    cout << "Finished TestErase" << endl;
}

// ----------------------------------------------------------------------------

void TestLookup( void )
{
    cout << "Starting TestLookup" << endl;

    StudentGrades grades( noDuplicates, noDuplicates + noDuplicateCount );
    const StudentGrades & cGrades = grades;

    // find, mutable and const.
    StudentGradeIter f = grades.find( "Clay" );
    assert( f != grades.end() );
    assert( f->second == 91 );
    assert( grades.find( "Zoe" ) == grades.end() );

    StudentGradeCIter cf = cGrades.find( "Clay" );
    assert( cf != cGrades.end() );
    assert( cf->second == 91 );
    assert( cGrades.find( "Zoe" ) == cGrades.end() );

    // count is 0 or 1.
    assert( grades.count( "Clay" ) == 1 );
    assert( grades.count( "Zoe" ) == 0 );

    // lower_bound is the first element not less than the key.
    assert( grades.lower_bound( "Clay" )->first == "Clay" );
    assert( grades.lower_bound( "Cz" )->first == "Dina" );
    assert( grades.lower_bound( "Zoe" ) == grades.end() );

    // upper_bound is the first element greater than the key.
    assert( grades.upper_bound( "Clay" )->first == "Dina" );
    assert( grades.upper_bound( "Greg" ) == grades.end() );

    // equal_range yields the single matching element, or an empty range.
    ::std::pair< StudentGradeIter, StudentGradeIter > er = grades.equal_range( "Clay" );
    assert( ::std::distance( er.first, er.second ) == 1 );
    assert( er.first->first == "Clay" );
    er = grades.equal_range( "Zoe" );
    assert( er.first == er.second );
    assert( er.first == grades.end() );

    // Const overloads.
    assert( cGrades.lower_bound( "Clay" )->first == "Clay" );
    assert( cGrades.upper_bound( "Clay" )->first == "Dina" );
    ::std::pair< StudentGradeCIter, StudentGradeCIter > cer = cGrades.equal_range( "Clay" );
    assert( ::std::distance( cer.first, cer.second ) == 1 );

    // Lookups on an empty container.
    StudentGrades empty;
    assert( empty.find( "Anne" ) == empty.end() );
    assert( empty.count( "Anne" ) == 0 );
    assert( empty.lower_bound( "Anne" ) == empty.end() );
    assert( empty.upper_bound( "Anne" ) == empty.end() );
    ::std::pair< StudentGradeIter, StudentGradeIter > eer = empty.equal_range( "Anne" );
    assert( eer.first == eer.second );

    cout << "Finished TestLookup" << endl;
}

// ----------------------------------------------------------------------------

void TestObservers( void )
{
    cout << "Starting TestObservers" << endl;

    StudentGrades grades;

    StudentGrades::key_compare keyComp = grades.key_comp();
    assert( keyComp( "Anne", "Bill" ) );
    assert( !keyComp( "Bill", "Anne" ) );

    StudentGrades::value_compare valComp = grades.value_comp();
    GradeInfo a = ::std::make_pair( ::std::string( "Anne" ), 1u );
    GradeInfo b = ::std::make_pair( ::std::string( "Bill" ), 2u );
    assert( valComp( a, b ) );
    assert( !valComp( b, a ) );

    assert( grades.max_size() > 0 );
    assert( grades.max_size() >= grades.size() );

    cout << "Finished TestObservers" << endl;
}

// ----------------------------------------------------------------------------

void TestSwapClear( void )
{
    cout << "Starting TestSwapClear" << endl;

    StudentGrades a( noDuplicates, noDuplicates + noDuplicateCount );
    StudentGrades b;
    b[ "Zoe" ] = 50;

    a.swap( b );
    assert( a.size() == 1 );
    assert( a.find( "Zoe" ) != a.end() );
    assert( b.size() == noDuplicateCount );
    assert( b.find( "Anne" ) != b.end() );

    // Free swap function.
    swap( a, b );
    assert( a.size() == noDuplicateCount );
    assert( a.find( "Anne" ) != a.end() );
    assert( b.size() == 1 );

    a.clear();
    assert( a.empty() );
    assert( a.begin() == a.end() );

    cout << "Finished TestSwapClear" << endl;
}

// ----------------------------------------------------------------------------

void TestComparisons( void )
{
    cout << "Starting TestComparisons" << endl;

    StudentGrades a( noDuplicates, noDuplicates + noDuplicateCount );
    StudentGrades b( noDuplicates, noDuplicates + noDuplicateCount );

    assert( a == b );
    assert( !( a != b ) );
    assert( !( a < b ) );
    assert( !( a > b ) );
    assert( a <= b );
    assert( a >= b );

    // Same keys, different value: b becomes smaller at the first pair.
    b.find( "Anne" )->second = 99;
    assert( a != b );
    assert( !( a == b ) );
    assert( a > b );
    assert( !( a < b ) );
    assert( a >= b );
    assert( !( a <= b ) );

    // A proper prefix compares less.
    StudentGrades c;
    c[ "Anne" ] = 100;
    assert( c < a );
    assert( a > c );
    assert( c <= a );
    assert( a >= c );

    // Empty compares less than any non-empty map.
    StudentGrades empty;
    assert( empty < c );
    assert( empty <= c );
    assert( c > empty );
    assert( !( c < empty ) );

    cout << "Finished TestComparisons" << endl;
}

// ----------------------------------------------------------------------------

void TestCustomComparator( void )
{
    cout << "Starting TestCustomComparator" << endl;

    ReverseGrades grades;
    grades.insert( ::std::make_pair( ::std::string( "Anne" ), 100u ) );
    grades.insert( ::std::make_pair( ::std::string( "Bill" ),  88u ) );
    grades.insert( ::std::make_pair( ::std::string( "Clay" ),  91u ) );
    assert( grades.size() == 3 );

    // Iteration follows the comparator, so keys come out in reverse order.
    ReverseGrades::iterator it = grades.begin();
    assert( it->first == "Clay" ); ++it;
    assert( it->first == "Bill" ); ++it;
    assert( it->first == "Anne" );

    // Lookups honor the reversed ordering.
    assert( grades.find( "Bill" ) != grades.end() );
    assert( grades.find( "Bill" )->second == 88 );
    assert( grades.find( "Zoe" ) == grades.end() );
    assert( grades.lower_bound( "Bill" )->first == "Bill" );
    assert( grades.upper_bound( "Bill" )->first == "Anne" );

    // key_comp exposes the same reversed predicate.
    assert( grades.key_comp()( "Zoe", "Anne" ) );
    assert( !grades.key_comp()( "Anne", "Zoe" ) );

    cout << "Finished TestCustomComparator" << endl;
}

// ----------------------------------------------------------------------------

int main( int argc, const char * const argv[] )
{
    (void)argc;
    (void)argv;
    char ender;

    TestEmptyAssocVector();
    TestAssocVectorCtor();
    TestElementAccess();
    TestInsert();
    TestErase();
    TestLookup();
    TestObservers();
    TestSwapClear();
    TestComparisons();
    TestCustomComparator();

    cout << "Press <Enter> key to finish. " << endl;
    cin.get( ender );

    return 0;
}

// ----------------------------------------------------------------------------
