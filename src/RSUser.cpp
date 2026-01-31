#include "RSUser.h"
#include "RecommenderSystem.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <ostream>
#include <cmath>

RSUser::RSUser(const std::string& username, rank_map ranks,
    const std::shared_ptr<RecommenderSystem>& rs) :
    _username(username), _ranks(std::move(ranks)), _rs(rs) {
    if (!_rs) throw std::invalid_argument("RSUser: RecommenderSystem is null!");
}

const std::string& RSUser::get_name() const { return _username; }

void RSUser::add_movie_to_rs(const std::string &name, int year, const std::vector<double>& features, double rate) {
	// validate rate
    if (std::isnan(rate) || rate < 1.0 || rate > 10.0) {
        throw std::invalid_argument("RSUser: rate must be in [1, 10]!");
    }
	// add movie to recommender system
    sp_movie movie = _rs->add_movie(name, year, features);
    if (!movie) {
        throw std::runtime_error("RSUser: movie not found after adding to recommender system!");
    }
	// add movie and rate to user's ranks
    _ranks[movie] = rate;
}

const rank_map& RSUser::get_ranks() const { return _ranks; }

sp_movie RSUser::get_recommendation_by_content() const {
    return _rs->recommend_by_content(*this);
}

sp_movie RSUser::get_recommendation_by_cf(int k) const {
    return _rs->recommend_by_cf(*this, k);
}

double RSUser::get_prediction_score_for_movie(const std::string& name, int year, int k) const {
	// get movie from recommender system
    sp_movie movie = _rs->get_movie(name, year);
    if (!movie) {
        throw std::runtime_error("RSUser: (" + name + ", " + std::to_string(year) + ") movie not found in recommender system!");
    }
	// predict movie score using recommender system
    return _rs->predict_movie_score(*this, movie, k);
}

std::ostream& operator<<(std::ostream& os, const RSUser& user) {
	// print user in format: "name: <username>\n<recommender system info>\n"
    os << "name: " << user.get_name() << '\n' << *user._rs;
    return os;
}
