////////////////////////////////////////////////////////////////////////////////
// The Loki Library
// Copyright (c) 2006 by Guillaume Chatelet
//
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
//
// This code DOES NOT accompany the book:
// Alexandrescu, Andrei. "Modern C++ Design: Generic Programming and Design
//     Patterns Applied". Copyright (c) 2001. Addison-Wesley.
//
////////////////////////////////////////////////////////////////////////////////
#ifndef LOKI_KEY_INC_
#define LOKI_KEY_INC_

// $Id$

#include <loki/Factory.h>

#include <tuple>

namespace Loki {

template <class Factory, typename IdentifierType>
class Key;

template <class F, typename I>
bool operator==(const Key<F, I> &k1, const Key<F, I> &k2);

template <class F, typename I>
bool operator<(const Key<F, I> &k1, const Key<F, I> &k2);

/**
 * A Key class
 */
template <class Factory, typename IdentifierType>
class Key {
    typedef typename Factory::Parm1 Parm1;
    typedef typename Factory::Parm2 Parm2;
    typedef typename Factory::Parm3 Parm3;
    typedef typename Factory::Parm4 Parm4;
    typedef typename Factory::Parm5 Parm5;
    typedef typename Factory::Parm6 Parm6;
    typedef typename Factory::Parm7 Parm7;
    typedef typename Factory::Parm8 Parm8;
    typedef typename Factory::Parm9 Parm9;
    typedef typename Factory::Parm10 Parm10;
    typedef typename Factory::Parm11 Parm11;
    typedef typename Factory::Parm12 Parm12;
    typedef typename Factory::Parm13 Parm13;
    typedef typename Factory::Parm14 Parm14;
    typedef typename Factory::Parm15 Parm15;

   public:
    // member variables
    int count;  // should be const, but constness prevent default copy ctor
    IdentifierType id;
    Parm1 p1;
    Parm2 p2;
    Parm3 p3;
    Parm4 p4;
    Parm5 p5;
    Parm6 p6;
    Parm7 p7;
    Parm8 p8;
    Parm9 p9;
    Parm10 p10;
    Parm11 p11;
    Parm12 p12;
    Parm13 p13;
    Parm14 p14;
    Parm15 p15;

    // member functions
    Key() : count(-1) {}

    Key(const IdentifierType &id) : count(0) { this->id = id; }

    Key(const IdentifierType &id, Parm1 &p1) : count(1) {
        this->id = id;
        this->p1 = p1;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2) : count(2) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3) : count(3) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4)
        : count(4) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5)
        : count(5) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6)
        : count(6) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7)
        : count(7) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8)
        : count(8) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9)
        : count(9) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9, Parm10 &p10)
        : count(10) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
        this->p10 = p10;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9, Parm10 &p10,
        Parm11 &p11)
        : count(11) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
        this->p10 = p10;
        this->p11 = p11;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9, Parm10 &p10,
        Parm11 &p11, Parm12 &p12)
        : count(12) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
        this->p10 = p10;
        this->p11 = p11;
        this->p12 = p12;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9, Parm10 &p10,
        Parm11 &p11, Parm12 &p12, Parm13 &p13)
        : count(13) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
        this->p10 = p10;
        this->p11 = p11;
        this->p12 = p12;
        this->p13 = p13;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9, Parm10 &p10,
        Parm11 &p11, Parm12 &p12, Parm13 &p13, Parm14 &p14)
        : count(14) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
        this->p10 = p10;
        this->p11 = p11;
        this->p12 = p12;
        this->p13 = p13;
        this->p14 = p14;
    }

    Key(const IdentifierType &id, Parm1 &p1, Parm2 &p2, Parm3 &p3, Parm4 &p4,
        Parm5 &p5, Parm6 &p6, Parm7 &p7, Parm8 &p8, Parm9 &p9, Parm10 &p10,
        Parm11 &p11, Parm12 &p12, Parm13 &p13, Parm14 &p14, Parm15 &p15)
        : count(15) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
        this->p4 = p4;
        this->p5 = p5;
        this->p6 = p6;
        this->p7 = p7;
        this->p8 = p8;
        this->p9 = p9;
        this->p10 = p10;
        this->p11 = p11;
        this->p12 = p12;
        this->p13 = p13;
        this->p14 = p14;
        this->p15 = p15;
    }

    template <class F, typename I>
    friend bool operator==(const Key<F, I> &k1, const Key<F, I> &k2);

    template <class F, typename I>
    friend bool operator<(const Key<F, I> &k1, const Key<F, I> &k2);
};

template <class F, typename I>
bool operator==(const Key<F, I> &k1, const Key<F, I> &k2) {
    if (k1.count != k2.count) return false;
    switch (k1.count) {
        case -1:
            return true;
        case 0:
            if (k1.id == k2.id)
                return true;
            else
                return false;
        case 1:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1))
                return true;
            else
                return false;
        case 2:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2))
                return true;
            else
                return false;
        case 3:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3))
                return true;
            else
                return false;
        case 4:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4))
                return true;
            else
                return false;
        case 5:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5))
                return true;
            else
                return false;
        case 6:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6))
                return true;
            else
                return false;
        case 7:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7))
                return true;
            else
                return false;
        case 8:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8))
                return true;
            else
                return false;
        case 9:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9))
                return true;
            else
                return false;
        case 10:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9) && (k1.p10 == k2.p10))
                return true;
            else
                return false;
        case 11:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9) && (k1.p10 == k2.p10) && (k1.p11 == k2.p11))
                return true;
            else
                return false;
        case 12:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9) && (k1.p10 == k2.p10) && (k1.p11 == k2.p11) &&
                (k1.p12 == k2.p12))
                return true;
            else
                return false;
        case 13:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9) && (k1.p10 == k2.p10) && (k1.p11 == k2.p11) &&
                (k1.p12 == k2.p12) && (k1.p13 == k2.p13))
                return true;
            else
                return false;
        case 14:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9) && (k1.p10 == k2.p10) && (k1.p11 == k2.p11) &&
                (k1.p12 == k2.p12) && (k1.p13 == k2.p13) && (k1.p14 == k2.p14))
                return true;
            else
                return false;
        case 15:
            if ((k1.id == k2.id) && (k1.p1 == k2.p1) && (k1.p2 == k2.p2) &&
                (k1.p3 == k2.p3) && (k1.p4 == k2.p4) && (k1.p5 == k2.p5) &&
                (k1.p6 == k2.p6) && (k1.p7 == k2.p7) && (k1.p8 == k2.p8) &&
                (k1.p9 == k2.p9) && (k1.p10 == k2.p10) && (k1.p11 == k2.p11) &&
                (k1.p12 == k2.p12) && (k1.p13 == k2.p13) &&
                (k1.p14 == k2.p14) && (k1.p15 == k2.p15))
                return true;
            else
                return false;
        default:
            return false;
    }
}

// Lexicographical comparison. Combining the per-component tests with || would
// let both a < b and b < a hold at once, violating the strict weak ordering
// std::map relies on (CachedFactory stores keys in a std::map). The count is
// compared first so keys built from different parameter lists stay ordered.
template <class F, typename I>
bool operator<(const Key<F, I> &k1, const Key<F, I> &k2) {
    switch (k1.count) {
        case -1:
            return false;
        case 0:
            return std::tie(k1.count, k1.id) < std::tie(k2.count, k2.id);
        case 1:
            return std::tie(k1.count, k1.id, k1.p1) <
                   std::tie(k2.count, k2.id, k2.p1);
        case 2:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2);
        case 3:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3);
        case 4:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4);
        case 5:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4,
                            k1.p5) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5);
        case 6:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6) < std::tie(k2.count, k2.id, k2.p1, k2.p2,
                                              k2.p3, k2.p4, k2.p5, k2.p6);
        case 7:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7) < std::tie(k2.count, k2.id, k2.p1,
                                                     k2.p2, k2.p3, k2.p4, k2.p5,
                                                     k2.p6, k2.p7);
        case 8:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8);
        case 9:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8, k2.p9);
        case 10:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9, k1.p10) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8, k2.p9, k2.p10);
        case 11:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9, k1.p10, k1.p11) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8, k2.p9, k2.p10, k2.p11);
        case 12:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9, k1.p10, k1.p11,
                            k1.p12) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8, k2.p9, k2.p10, k2.p11, k2.p12);
        case 13:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9, k1.p10, k1.p11, k1.p12,
                            k1.p13) < std::tie(k2.count, k2.id, k2.p1, k2.p2,
                                               k2.p3, k2.p4, k2.p5, k2.p6,
                                               k2.p7, k2.p8, k2.p9, k2.p10,
                                               k2.p11, k2.p12, k2.p13);
        case 14:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9, k1.p10, k1.p11, k1.p12,
                            k1.p13, k1.p14) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8, k2.p9, k2.p10, k2.p11, k2.p12,
                            k2.p13, k2.p14);
        case 15:
            return std::tie(k1.count, k1.id, k1.p1, k1.p2, k1.p3, k1.p4, k1.p5,
                            k1.p6, k1.p7, k1.p8, k1.p9, k1.p10, k1.p11, k1.p12,
                            k1.p13, k1.p14, k1.p15) <
                   std::tie(k2.count, k2.id, k2.p1, k2.p2, k2.p3, k2.p4, k2.p5,
                            k2.p6, k2.p7, k2.p8, k2.p9, k2.p10, k2.p11, k2.p12,
                            k2.p13, k2.p14, k2.p15);
        default:
            return false;
    }
}

}  // namespace Loki

#endif  // end file guardian
