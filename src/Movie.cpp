
#include "Movie.h"

#include <functional>

#define RES_MULT 31


std::size_t sp_movie_hash(const sp_movie& movie){
    // hash is based on movie name + year
    if (!movie) return 0;
    std::size_t res = HASH_START;
    res = res * RES_MULT + std::hash<std::string>()(movie->get_name());
    res = res * RES_MULT + std::hash<int>()(movie->get_year());
    return res;
}

bool sp_movie_equal(const sp_movie& m1,const sp_movie& m2){
	// equality is based on movie name + year
    if (m1 == m2) return true;
    if (!m1 || !m2) return false;
    return !(*m1 < *m2) && !(*m2 < *m1);
}

Movie::Movie(const std::string &name, int year) :
_name(name),_year(year){}

const std::string& Movie::get_name() const noexcept { return _name; }

int Movie::get_year() const noexcept { return _year; }

bool operator<(const Movie& lhs, const Movie& rhs) {
    return (lhs._year < rhs._year) || (lhs._year == rhs._year && lhs._name < rhs._name);
}

std::ostream& operator<<(std::ostream& os, const Movie& movie) {
	// print movie in format: "<name> (<year>)\n"
    os << movie.get_name() << " (" << movie.get_year() << ")\n";
    return os;
}

