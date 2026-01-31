#ifndef MOVIE_H
#define MOVIE_H

#include <ostream>
#include <memory>
#include <string>

#define HASH_START 17

/*
* @class Movie
* @brief Movie used in Recommender System
* @var _name Name of the movie
* @var _year Year the movie was made
*/
class Movie;

typedef std::shared_ptr<Movie> sp_movie;

/*
* @brief Hash function type for unordered_map with sp_movie keys
*/
typedef std::size_t (*hash_func)(const sp_movie& movie);

/*
* @brief Equal function type for unordered_map with sp_movie keys
*/
typedef bool (*equal_func)(const sp_movie& m1,const sp_movie& m2);

/*
* @brief Hash function used for an unordered_map
*/
std::size_t sp_movie_hash(const sp_movie& movie);

/*
* @brief Equal function used for an unordered_map
*/
bool sp_movie_equal(const sp_movie& m1,const sp_movie& m2);

class Movie
{
public:
    /*
	 * @brief Constructs a Movie with given name and year
     * @param name Name of movie
     * @param year Year whcih the movie was made
     */
    Movie(const std::string& name, int release_year);

    /*
     * @brief Name getter
     * @return const reference to the name of the movie
     */
    const std::string& get_name() const noexcept;

    /*
	 * @brief Year getter
     * @return int representing the year movie was made
     */
    int get_year() const noexcept;

	/*
     * @brief Operator< for two movies
     * @param rhs Right-hand side movie
     * @param lhs Left-hand side movie
     * @return true if (lhs.year) < rhs.year or
     * (rhs.year == lhs.year && lhs.name < rhs.name) else return false
     */
    friend bool operator<(const Movie& lhs, const Movie& rhs);

    /*
     * @brief Operator<< for movie
     * @param os Output stream to output info with
     * @param movie Movie to output
	 * @return reference to the ostream after outputting movie info
     */
    friend std::ostream& operator<<(std::ostream& s, const Movie& movie);
private:
    std::string _name;
    int _year;
};


#endif //MOVIE_H
