
module;
#include <SDL3/SDL.h>
#include <nlohmann/json.hpp>

module best_scores;

namespace shootemup {
    BestScores::BestScores(std::string fileName) : filePath_{std::string{SDL_GetBasePath()} + fileName} {
        load();
    }

    int BestScores::get(std::string_view difficulty) const {
        const auto found{scores_.find(difficulty)};
        return found == scores_.end() ? 0 : found->second;
    }

    bool BestScores::submit(std::string_view difficulty, int score) {
        if (score <= get(difficulty)) {
            return false;
        }
        scores_.insert_or_assign(std::string{difficulty}, score);
        save();
        return true;
    }

    void BestScores::load() {
        std::ifstream file{filePath_};
        if (!file) {
            return; // pas encore de fichier : aucun record
        }
        const auto data{nlohmann::json::parse(file, nullptr, false)};
        if (data.is_discarded() || !data.is_object()) {
            return; // fichier abîmé : on repart de zéro
        }
        for (const auto &[difficulty, score]: data.items()) {
            if (score.is_number_integer()) {
                scores_.insert_or_assign(difficulty, score.get<int>());
            }
        }
    }

    void BestScores::save() const {
        std::ofstream file{filePath_};
        file << nlohmann::json(scores_).dump(4);
    }
}
