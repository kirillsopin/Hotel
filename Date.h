#pragma once
#include <string>
#include <iostream>

using namespace std;

struct Date
{
    int y, m, d;

    Date() : y(0), m(0), d(0) {}
    Date(int yy, int mm, int dd) : y(yy), m(mm), d(dd) {}

    static bool TryParse(const string& s, Date& out)
    {
        if (s.size() != 10) return false;
        if (s[4] != '-' || s[7] != '-') return false;

        auto isDigit = [](char c) { return c >= '0' && c <= '9'; };
        for (int i : {0, 1, 2, 3, 5, 6, 8, 9})
            if (!isDigit(s[i])) return false;

        out.y = (s[0] - '0') * 1000 + (s[1] - '0') * 100 + (s[2] - '0') * 10 + (s[3] - '0');
        out.m = (s[5] - '0') * 10 + (s[6] - '0');
        out.d = (s[8] - '0') * 10 + (s[9] - '0');

        if (out.m < 1 || out.m > 12) return false;
        if (out.d < 1 || out.d > 31) return false; // упрощенно
        return true;
    }

    bool operator<(const Date& other) const
    {
        if (y != other.y) return y < other.y;
        if (m != other.m) return m < other.m;
        return d < other.d;
    }

    bool operator==(const Date& other) const
    {
        return y == other.y && m == other.m && d == other.d;
    }

    static string ToString(const Date& dt)
    {
        auto two = [](int x)
            {
                string s = to_string(x);
                if ((int)s.size() == 1) s = "0" + s;
                return s;
            };

        return to_string(dt.y) + "-" + two(dt.m) + "-" + two(dt.d);
    }
};

// диапазоны [a1, a2) и [b1, b2) пересекаются если a1 < b2 && b1 < a2
inline bool RangesOverlap(const Date& a1, const Date& a2, const Date& b1, const Date& b2)
{
    return (a1 < b2) && (b1 < a2);
}


