#include "RecommenderSystemLoader.h"
#include "RSUsersLoader.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <vector>

/*
* @brief Prints the menu of operations
*/
static void print_menu() {
	std::cout << "\nChoose operation:\n"
		<< "1. predict\n"
		<< "2. recommend_by_cf\n"
		<< "3. recommend_by_content\n"
		<< "Q. quit\n"
		<< "> ";
}

/*
* @brief Finds a user by username in a vector of users
* @param users Vector of users
* @param username Username to find
* @return Iterator to the found user, or users.end() if not found
*/
static std::vector<RSUser>::iterator find_user(std::vector<RSUser>& users, const std::string& username) {
	for (auto it = users.begin(); it != users.end(); it++) {
		if (it->get_name() == username) {
			return it;
		}
	}
	return users.end();
}

/*
* @brief Finds a user by username in a vector of users (const version)
* @param users Vector of users
* @param username Username to find
* @return Iterator to the found user, or users.end() if not found
*/
static std::vector<RSUser>::const_iterator find_user(const std::vector<RSUser>& users, const std::string& username) {
	for (auto it = users.begin(); it != users.end(); it++) {
		if (it->get_name() == username) {
			return it;
		}
	}
	return users.end();
}

int main(int argc, char* argv[]) {
	// validate arguments
	if (argc != 3) {
		std::cerr << "Usage: " << argv[0] << " <users_file> <recommender_system_file>\n";
		return EXIT_FAILURE;
	}

	try {
		const std::string users_file = argv[1];
		const std::string rs_file = argv[2];

		// load recommender system
		auto rs = RecommenderSystemLoader::create_rs_from_movies_file(rs_file);

		std::cout << "recommender system loaded successfully.\n";

		// load users
		auto users = RSUsersLoader::create_users_from_file(users_file, rs);

		std::cout << "users loaded successfully.\n";

		// interactive loop
		while (true) {
			print_menu();

			// read operation code
			std::string operation_code;

			if (!(std::cin >> operation_code)) {
				std::cout << "\nGoodbye!\n";
				break;
			}

			// quit operation
			if (operation_code == "Q" || operation_code == "q") {
				std::cout << "Goodbye!\n";
				break;
			}

			// predict operation
			if (operation_code == "1") {
				std::string username, movie_name;
				int year, k;

				std::cout << "Enter <username> <movie_name> <year> <k>:\n";
				std::cin >> username >> movie_name >> year >> k;

				auto user_it = find_user(users, username);
				if (user_it == users.end()) {
					std::cout << "User not found!\n";
					continue;
				}
				double score = user_it->get_prediction_score_for_movie(movie_name, year, k);
				std::cout << "Predicted score: " << score << "\n";
			}

			// recommend by cf operation
			else if (operation_code == "2") {
				std::string username;
				int k;

				std::cout << "Enter <username> <k>:\n";
				std::cin >> username >> k;

				auto user_it = find_user(users, username);
				if (user_it == users.end()) {
					std::cout << "User not found!\n";
					continue;
				}
				sp_movie rec = user_it->get_recommendation_by_cf(k);
				std::cout << "Recommended movie: " << *rec << "\n";
			}

			// recommend by content operation
			else if (operation_code == "3") {
				std::string username;

				std::cout << "Enter <username>:\n";
				std::cin >> username;

				auto user_it = find_user(users, username);
				if (user_it == users.end()) {
					std::cout << "User not found!\n";
					continue;
				}
				sp_movie rec = user_it->get_recommendation_by_content();
				std::cout << "Recommended movie: " << *rec << "\n";
			}

			else {
				std::cout << "Invalid operation.\n";
			}
		}
	}
	// handle exceptions
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << "\n";
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}