#ifndef TIME_RESERVATION_HPP
#define TIME_RESERVATION_HPP

#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

inline int64_t to_micro(float t)
{   return std::llround(static_cast<double>(t) * 1000000.0);}

struct Time_scale
{
    public:
        int64_t start;
        int64_t end;

        Time_scale(float , float);

        bool operator == (const Time_scale &) const;
        bool operator != (const Time_scale &) const;
        bool overlaps(const Time_scale&);

};

inline Time_scale::Time_scale(float a , float b)
{
    if(a < b)
    {
        start = to_micro(a);
        end = to_micro(b);
    }
    else
    {
        start = to_micro(b);
        end = to_micro(a);
    }
}


inline bool Time_scale :: operator == (const Time_scale& other) const
{   return start == other.start && end == other.end;}

inline bool Time_scale :: operator != (const Time_scale& other) const
{   return start != other.start || end != other.end;}

inline bool Time_scale :: overlaps(const Time_scale & tim)
{   return (start > tim.start && start > tim.end) || (end < tim.start && end < tim.end);}

class Slot_time
{
    private:
        std::vector<Time_scale> times;
    public:
        bool add (Time_scale &);
        const std::vector<Time_scale>& get();
        bool delet (size_t);
        bool delet (const Time_scale &);
};

inline bool Slot_time :: add (Time_scale& a)
{
    for(auto & vec : times)
    {
        if(vec.overlaps(a))
            {return false;}
    }
    times.push_back(a);
    return true;
}

inline const std::vector<Time_scale> & Slot_time :: get()
{   return times;}

inline bool Slot_time :: delet (size_t a)
{
    if(times.size() <=  a)
        {return false;}
    times.erase(times.begin() + static_cast<std::ptrdiff_t>(a));
    return true;
}

inline bool Slot_time :: delet (const Time_scale & ts)
{
    auto it = std::find(times.begin(), times.end(), ts);
    if (it == times.end())
        return false;
    times.erase(it);
    return true;
}

#endif



