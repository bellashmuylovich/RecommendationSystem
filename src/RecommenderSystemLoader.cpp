#include "RecommenderSystemLoader.h"

#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <string>

#define FEATURE_MAX 10
#define FEATURE_MIN 1

std::shared_ptr<RecommenderSystem> RecommenderSystemLoader::create_rs_from_movies_file (const std::string &movies_file_path){
	// create empty RecommenderSystem
    auto rs = std::make_shared<RecommenderSystem>();
	// open file
    std::ifstream file(movies_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("RecommenderSystemLoader: failed opening file!");
    }
    std::string line;
	// read file line by line
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string data;
        if (!(stream >> data)) continue;
		// extract title and year
        auto pos = data.rfind('-');
        if (pos == std::string::npos || pos == 0 || pos == data.size() - 1) {
            throw std::runtime_error("RecommenderSystemLoader: failed to read data!");
        }
        std::string title = data.substr(0, pos);
        int year = std::stoi(data.substr(pos + 1));
		// extract features
        std::vector<double> features;
        while (stream >> data) {
                double feature = std::stod(data);
                if (FEATURE_MIN <= feature && feature <= FEATURE_MAX) {
                    features.push_back(feature);
                }
                else {
                    throw std::runtime_error("RecommenderSystemLoader: invalid feature!");
                }
        }
        if (features.empty()) {
            throw std::runtime_error("RecommenderSystemLoader: movie has no features!");
        }
		// add movie to recommender system
        rs->add_movie(title, year, features);
    }
    return rs;
}
