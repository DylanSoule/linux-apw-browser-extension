#include <nlohmann/json_fwd.hpp>

using json = nlohmann::json;

class ApwClient {
    public:
        json getAllMatches(json& searchParams);

        std::string getPassword(std::string apwId);


};