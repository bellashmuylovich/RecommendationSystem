#ifndef USER_H
#define USER_H

#include "Movie.h"

#include <unordered_map>
#include <vector>
#include <string>
#include <memory>

class RecommenderSystem;
typedef std::unordered_map<sp_movie, double, hash_func, equal_func> rank_map;

/*
* @class RSUser
* @brief User of Recommender System
* @var _username usernme of the user
* @var _ranks Map of movies and their ranks given by the user
*/
class RSUser
{
public:
	/*
	 * @brief Constructs a user with a given name, ranks map and recommender system
	 * @param username username
	 * @param ranks map of movies and their ranks
	 * @param rs recommender system
	 * @throws invalid_argument if rs is nullptr
	 */
	RSUser(const std::string& username, rank_map ranks, const std::shared_ptr<RecommenderSystem>& rs);

	/*
	 * @brief Username getter
	 * @return string representing the username
	 */
	const std::string& get_name() const;

	/*
	 * @brief Adds a movie to the DB
	 * @param name Name of movie
     * @param year Year in which the was made
	 * @param features	Vector of the movie's features
	 * @param rate The user rate for this movie
	 * @throws invalid_argument if rate is not in [1, 10]
	 * @throws runtime_error if movie could not be added to the recommender system
	 */
	void add_movie_to_rs(const std::string &name, int year,
                         const std::vector<double>& features,
                         double rate);

    /*
	 * @brief Ranks getter
	 * @return const reference to the rank map of the user
     */
    const rank_map& get_ranks() const;

	/*
	 * @brief Makes a recommendation according to the movie's content
	 * @return Shared pointer to a movie recommendation
	 */
	sp_movie get_recommendation_by_content() const;

	/*
	 * @brief Makes a recommendation according to the cosine similarity recommendation method
	 * @param k Number of the most similar movies to calculate by
	 * @return Shared pointer to a movie recommendation
	 */
	sp_movie get_recommendation_by_cf(int k) const;

	/*
	 * @brief Predicts the score for a given movie
	 * @param name The name of the movie
	 * @param year The year in which the movie was made
	 * @param k Number of the most similar movies to predict the score by
	 * @return double representing the predicted score for the given movie
	 * @throws runtime_error if the movie is not in the recommender system
	 */
	double get_prediction_score_for_movie(const std::string& name,
                                          int year, int k) const;

	/*
	 * @brief Output stream operator
	 * @param os The output stream
	 * @param user The user
	 * @return Output stream after printing the user info
	 */

    friend std::ostream& operator<<(std::ostream& os, const RSUser& user);

private:
    std::string _username;
    rank_map _ranks;
    std::shared_ptr<RecommenderSystem> _rs;
};



#endif //USER_H
