#ifndef RECOMMENDERSYSTEM_H
#define RECOMMENDERSYSTEM_H

#include <map>
#include <vector>
#include <string>
#include <iosfwd>

#include "Movie.h"
#include "RSUser.h"

typedef bool (*sp_movie_cmp) (const sp_movie& movie1,
        const sp_movie& movie2);

/*
* @class RecommenderSystem
* @brief A system that recommends movies based on content or collaborative filtering, and predicts movie scores.
* @var _movies A map of movies and their feature vectors
*/
class RecommenderSystem
{
public:

    /*
	* @brief Constructs an empty RecommenderSystem
    */
	explicit RecommenderSystem();

    /*
     * @brief Adds a new movie to the recommender system
     * @param name Name of the movie
     * @param year Year in which the movie was made
     * @param features Features vector of the movie
     * @return Shared pointer for movie in recommender system
	 * @throws invalid_argument if features vector is empty
	 * @throws invalid_argument if features vector size does not match existing movies
	 * @throws runtime_error if movie already exists in recommender system
     */
	sp_movie add_movie(const std::string& name, int year,
                       const std::vector<double>& features);

    /*
	 * @brief Recommends a movie based on content
	 * @param user User to recommend the movie for
     * @return Shared pointer to the recommended 
     * @throws runtime_error no movies in recommender system
	 * @throws runtime_error if no unrated movies to recommend
     */
	sp_movie recommend_by_content(const RSUser& user) const;

    /*
	 * @brief Recommends a movie using collaborative filtering with k most similar movies
	 * @param user User to recommend the movie for
	 * @param k Number of most similar movies to consider
	 * @return Shared pointer to the recommended movie
	 * @throws runtime_error no movies in recommender system
	 * @throws runtime_error if no unrated movies to recommend
     */
	sp_movie recommend_by_cf(const RSUser& user, int k) const;


    /*
	 * @brief Predicts a user rating for a movie using collaborative filtering with k most similar movies
	 * @param user User to predict the score for
     * @param movie Movie's score to predict
	 * @param k Number of most similar movies to consider
     * @return Predicted score based on collaborative filtering 
     * @throws invalid_argument if the movie is not in the recommender system
	 * @throws invalid_argument is k is less than 1
	 * @throws runtime_error if not enough movies rated by user to make a prediction
     */
	double predict_movie_score(const RSUser& user, const sp_movie& movie, int k) const;

	/*
	 * @brief Gets a shared pointer to movie in recommender system
	 * @param name Name of the movie
	 * @param year Year in which the movie was made
	 * @return Shared pointer to movie in the recommender system
	 */
	sp_movie get_movie (const std::string& name, int year) const;

    /*
	* @brief Output stream operator
	* @param os The output stream
    * @param rs The recommender system
    * @return Output stream after printing the recommender system info
    */
    friend std::ostream& operator<< (std::ostream& os, const RecommenderSystem& rs);

private:

    std::map<sp_movie, std::vector<double>, sp_movie_cmp> _movies;

    //    helper functions

    /*
    * @brief Comperator used for ordering sp_movie keys 
    * @param movie1 First movie to compare
    * @param movie2 Second movie to compare 
    * @return True if movies are identical, false otherwise
    */
    static bool cmp (const sp_movie& movie1, const sp_movie& movie2);

    /*
    * @brief Calculates Norm of a vector
	* @param vec Vector to calculate the norm for
    * @return Norm of the vector
    */
    static double norm (const std::vector<double>& vec);

    /*
	* @brief Calculate Dot Product of two vectors
	* @param vec1 First vector
	* @param vec2 Second vector
	* @return Dot Product of the two vectors
	* @throws invalid_argument if vectors sizes do not match
    */
    static double dot (const std::vector<double>& vec1, const std::vector<double>& vec2);
    
    /*
	* @brief Normalizes a rank_map
	* @param ranks Rank map to normalize
	* @return Normalized rank map
    */
    static rank_map normalize (const rank_map& ranks);
};

#endif //RECOMMENDERSYSTEM_H
