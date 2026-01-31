#include "RSUsersLoader.h"
#include "RecommenderSystem.h"
#include "RSUser.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

#define RANK_MAX 10
#define RANK_MIN 1

std::vector<RSUser> RSUsersLoader::create_users_from_file(const std::string& users_file_path, const std::shared_ptr<RecommenderSystem>& rs) {
	// validate recommender system
    if (!rs) {
        throw std::invalid_argument("RSUsersLoader: recommendation system is null!");
    }
	// open file
    std::ifstream file(users_file_path);
    std::vector<sp_movie> movies;
    std::vector<RSUser> users;
    if (!file.is_open()) {
        throw std::runtime_error("RSUsersLoader: failed opening file!");
    }
    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("RSUsersLoader: empty users file!");
    }
    std::istringstream stream_movies(line);
    std::string data;
	// read file line by line
    while(stream_movies >> data) {
		// extract title and year
        auto pos = data.rfind('-');
        if (pos == std::string::npos || pos == 0 || pos == data.size() - 1) {
            throw std::runtime_error("RSUsersLoader: failed to read data!");
        }
        std::string title = data.substr(0, pos);
        int year = std::stoi(data.substr(pos + 1));
        sp_movie movie = rs->get_movie(title, year);
        if (!movie) {
            throw std::runtime_error("RSUsersLoader: movie not in recommendation system: " + data);
        }
		// add movie to movies vector
        movies.push_back(movie);

    }
	// read file line by line
    while (std::getline(file, line)) {
		// extract username
        std::istringstream stream_users(line);
        std::string name;
        rank_map ranks(0, sp_movie_hash, sp_movie_equal);
        if (!(stream_users >> name)) continue;
		// extract user rankings
        int i = 0;
        while(stream_users >> data) {
            if (i >= (int)movies.size()) {
                throw std::runtime_error("RSUsersLoader: ranks and movies count mismatch");
            }
            if (data == "NA") {
                ranks.insert({movies[i], NAN});
                i++;
            }
            else {
                double rank = std::stod(data);
                if (RANK_MIN <= rank && rank <= RANK_MAX) {
                    ranks.insert({movies[i], rank});
                    i++;
                }
                else {
                    throw std::runtime_error("RSUsersLoader: invalid rank!");
                }
            }
        }
        if (i != (int)movies.size()) {
            throw std::runtime_error("RSUsersLoader: ranks and movies count mismatch");
        }
		// add user to users vector
        users.emplace_back(name, std::move(ranks), rs);
    }
    return users;
}

