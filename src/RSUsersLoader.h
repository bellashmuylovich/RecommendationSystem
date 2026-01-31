#ifndef RSUSERLOADER_H
#define RSUSERLOADER_H

#include "RSUser.h"

#include <vector>
#include <string>
#include <memory>

/*
* @class RSUsersLoader
* @brief A loader class for creating RSUser instances from files
*/
class RSUsersLoader {

public:
    
    /*
	* @brief Deleted default constructor to prevent instantiation
    */
    RSUsersLoader() = delete;

    /*
	 * @brief Loads users and their movie ranks from a given file
     * @param users_file_path Path to the file of the users and their movie ranks
     * @param rs RecommendingSystem for the Users
     * @return Vector of the users created according to the file
     */
    static std::vector<RSUser> create_users_from_file(const std::string& users_file_path, const std::shared_ptr<RecommenderSystem>& rs);
};

#endif //RSUSERLOADER_H
