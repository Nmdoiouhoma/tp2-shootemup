export module best_scores;
import std;

export namespace shootemup {
    class BestScores {
    public:
        explicit BestScores(std::string fileName);

        [[nodiscard]] int get(std::string_view difficulty) const;

        // Retourne true si le score bat le record (pour afficher "Nouveau record")
        bool submit(std::string_view difficulty, int score);

    private:
        void load();

        void save() const;

        std::string filePath_;
        std::map<std::string, int, std::less<> > scores_{};
    };
}
