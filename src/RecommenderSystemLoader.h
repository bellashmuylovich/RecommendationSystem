
#ifndef RECOMMENDERSYSTEMLOADER_H
#define RECOMMENDERSYSTEMLOADER_H

#include "RecommenderSystem.h"

#include <memory>
#include <string>

/*
* @class RecommenderSystemLoader
* @brief A loader class for creating RecommenderSystem instances from files
*/
class RecommenderSystemLoader {

 public:
	/*
	* @brief Deleted default constructor to prevent instantiation
	*/
	RecommenderSystemLoader() = delete;

	/*
	* @brief Loads movies and their features from a given file
	* @param movies_file_path Path to the file of the movies
	* @return Smart pointer to the loaded RecommenderSystem
	*/
	static std::shared_ptr<RecommenderSystem> create_rs_from_movies_file(const std::string& movies_file_path);
};

#endif //RECOMMENDERSYSTEMLOADER_H
