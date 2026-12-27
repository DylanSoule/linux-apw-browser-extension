#include <nlohmann/json_fwd.hpp>

using json = nlohmann::json;


class ApwClient {
    public:
        json getAllMatches(json* searchParams = nullptr);

        std::string getPassword(std::string apwId);

        
};