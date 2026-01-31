#include "RecommenderSystem.h"
#include <cmath>
#include <map>
#include <stdexcept>
#include <utility>

bool RecommenderSystem::cmp (const sp_movie& movie1, const sp_movie& movie2) {
    return *movie1 < *movie2;
}

double RecommenderSystem::norm (const std::vector<double>& vec) {
    double res = 0;
    for (auto i : vec) {
        res += std::pow(i, 2);
    }
    return std::sqrt(res);
}

double RecommenderSystem::dot (const std::vector<double>& vec1, const std::vector<double>& vec2) {
	// validate vector sizes match
    if (vec1.size() != vec2.size()) {
        throw std::runtime_error("Error: vector sizes don't match!");
    }
    double res = 0;
    int size = vec1.size();
    for (int i = 0; i < size; i++) {
        res += (vec1[i] * vec2[i]);
    }
    return res;
}

rank_map RecommenderSystem::normalize (const rank_map& ranks) {
    rank_map normalized{0, sp_movie_hash, sp_movie_equal};
    double sum = 0;
    int count = 0;
	// calculate average of non-nan ranks
    for (const auto& i: ranks) {
        if (!std::isnan(i.second)) {
            sum += i.second;
            count++;
        }
    }
	// if no non-nan ranks, return original ranks
    if (count == 0) {
        for (const auto& ranking : ranks) normalized.insert(ranking);
        return normalized;
    }
    double avg = sum / count;
	// normalize ranks by subtracting average
    for (const auto& j: ranks) {
        if (!std::isnan(j.second)) {
            normalized.insert({j.first, (j.second - avg)});
        }
        else{
            normalized.insert({j.first, NAN});
        }
    }
    return normalized;
}

RecommenderSystem::RecommenderSystem() : _movies(&RecommenderSystem::cmp) {}

sp_movie RecommenderSystem::add_movie
(const std::string& name, int year, const std::vector<double>& features) {
	// validate features vector
    if (features.empty()) {
        throw std::invalid_argument("RecommenderSystem: features vector is empty!");
    }
    if (!_movies.empty() && features.size() != _movies.begin()->second.size()) {
        throw std::invalid_argument("RecommenderSystem: features vector size mismatch!");
    }
	// create movie and insert into _movies
    sp_movie movie = std::make_shared<Movie>(name, year);
    auto [it, inserted] = _movies.insert({ movie, features });
    if (!inserted) {
        throw std::runtime_error("RecommenderSystem: movie already exists in RecommenderSystem!");
    }
    return it->first;
}

sp_movie RecommenderSystem::recommend_by_content (const RSUser& user) const {
	// validate _movies is not empty
    if (_movies.empty()) {
        throw std::runtime_error("RecommenderSystem: _movies is empty!");
    }
	// create user preferences vector
    auto normalized = normalize(user.get_ranks());
    std::vector<double> preferences_vec;
    int size = _movies.begin()->second.size();
    for (int i = 0; i < size; i++) {
        double sum = 0;
        for (const auto& j: normalized) {
            auto movie_it = _movies.find(j.first);
            if (!std::isnan(j.second) && movie_it != _movies.end()) {
                sum += (movie_it->second[i] * j.second);
            }
        }
        preferences_vec.push_back(sum);
    }
	// find the unrated movie with the highest cosine similarity to preferences vector
    sp_movie max_movie;
    double max_res = NAN;
    double prefs_norm = norm(preferences_vec);
    for (const auto& i: normalized) {
        auto movie_it = _movies.find(i.first);
        if (std::isnan(i.second) && movie_it != _movies.end()) {
            double denom = norm(movie_it->second) * prefs_norm;
            double res = (denom == 0.0) ? 0.0 : dot(movie_it->second, preferences_vec) / denom;
            if (std::isnan(res)) continue;
            if (std::isnan(max_res)) {
                max_res = res;
                max_movie = i.first;
            }
            if (res > max_res) {
                max_res = res;
                max_movie = i.first;
            }
        }
    }
    if (!max_movie) {
        throw std::runtime_error("RecommenderSystem: no unrated movies to recommend!");
    }
    return max_movie;
}

sp_movie RecommenderSystem::recommend_by_cf (const RSUser& user, int k) const {
	// validate _movies is not empty
    if (_movies.empty()) {
        throw std::runtime_error("RecommenderSystem: _movies is empty!");
    }
	// find the unrated movie with the highest predicted score
    double max_res = NAN;
    sp_movie max_movie;
    for (const auto& i : user.get_ranks()) {
        if (std::isnan(i.second)) {
            double res = predict_movie_score(user, i.first, k);
            if (std::isnan(res)) continue;
            if (std::isnan(max_res)) {
                max_res = res;
                max_movie = i.first;
            }
            if (res > max_res) {
                max_res = res;
                max_movie = i.first;
            }
        }
    }
    if (!max_movie) {
        throw std::runtime_error("RecommenderSystem: no unrated movies to recommend!");
    }
    return max_movie;
}

double RecommenderSystem::predict_movie_score (const RSUser& user, const sp_movie& movie, int k) const {
	// validate arguments
    if (k < 1) {
        throw std::invalid_argument("RecommenderSystem: k must be larger than 0!");
    }
    auto target_movie_it = _movies.find(movie);
    if (target_movie_it == _movies.end()) {
        throw std::invalid_argument("RecommenderSystem: movie is not in RecommenderSystem movies!");
    }
	// calculate movies cosine similarities to target movie
    std::multimap<double, std::pair<sp_movie, double>> k_map;
    double target_movie_norm = norm(target_movie_it->second);
    for (const auto& i: user.get_ranks()) {
        auto movie_it = _movies.find(i.first);
        if (!std::isnan(i.second) && movie_it != _movies.end()) {
            double denom = norm(movie_it->second) * target_movie_norm;
            double res = (denom == 0.0) ? 0.0 : dot(movie_it->second,target_movie_it->second) / denom;
            if (std::isnan(res)) continue;
            k_map.insert({ res, {i.first, i.second} });
        }
    }
	// keep only top k similar movies
    int size = k_map.size();
    if (size < k) {
        throw std::runtime_error("RecommenderSystem: not enough movies rated by user to make a prediction!");
    }
    while (size > k) {
        k_map.erase(k_map.begin());
        size = k_map.size();
    }
	// calculate predicted score
    double reg_sum = 0;
    double mult_sum = 0;
    for (const auto& i : k_map) {
        reg_sum += i.first;
        mult_sum += i.first * i.second.second;
    }
    if (reg_sum == 0.0) return 0.0;
    double res = mult_sum / reg_sum;
    return res;
}

sp_movie RecommenderSystem::get_movie(const std::string& name, int year) const {
    sp_movie movie = std::make_shared<Movie>(name, year);
    auto movie_it = _movies.find(movie);
    return movie_it == _movies.end() ? nullptr : movie_it->first;
}

std::ostream &operator<< (std::ostream& os, const RecommenderSystem& rs) {
	// print recommender system movies 
    for (const auto& i: rs._movies) {
        os << *(i.first);
    }
    return os;
}