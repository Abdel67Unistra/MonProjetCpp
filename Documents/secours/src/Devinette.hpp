#ifndef DEVINETTE_HPP
#define DEVINETTE_HPP

#include "Chatbot.hpp"
#include <string>
#include <vector>
#include <set>

/**
 * @brief États possibles du jeu de devinettes.
 */
enum class GameState {
    INIT,       ///< État initial, affichage du menu
    PLAYER_GUESSING, ///< Mode où le joueur devine le mot de l'IA
    AI_GUESSING,     ///< Mode où l'IA devine le mot du joueur
    GAME_OVER        ///< Fin du jeu
};

/**
 * @class Devinette
 * @brief Gère la logique du jeu de devinettes avec l'IA.
 * 
 * Cette classe implémente un jeu de devinettes avec deux modes :
 * 1. Le joueur devine le mot choisi par l'IA
 * 2. L'IA devine le mot choisi par le joueur
 * 
 * Le jeu propose trois niveaux de difficulté qui déterminent
 * le nombre de questions disponibles pour chaque mode.
 */
class Devinette {
public:
    /**
     * @brief Constructeur
     * @param api_key Clé API pour le modèle d'IA
     * @param model_name Nom du modèle d'IA (par défaut: gpt-3.5-turbo)
     * @param server_url URL du serveur API (par défaut: https://api.openai.com/v1/chat/completions)
     */
    Devinette(const std::string& api_key, const std::string& model_name = "", const std::string& server_url = "https://api.openai.com/v1/chat/completions");
    
    /**
     * @brief Démarre le jeu
     */
    void start();

    /**
     * @brief Obtient l'état actuel du jeu
     * @return L'état actuel du jeu
     */
    GameState getGameState() const;
    
    /**
     * @brief Obtient le score du joueur
     * @return Le score du joueur
     */
    int getScorePlayer() const;
    
    /**
     * @brief Obtient le score de l'IA
     * @return Le score de l'IA
     */
    int getScoreAI() const;
    
    /**
     * @brief Vérifie si la partie actuelle est gagnée
     * @return true si la partie est gagnée, false sinon
     */
    bool isGameWon() const;

private:
    GameState game_state;
    int difficulty_level;
    int score_player;
    int score_ai;
    int max_attempts_player;
    int max_attempts_ai;
    bool debug_mode;
    Chatbot chatbot;

    /**
     * @brief Affiche l'écran de bienvenue
     */
    void displayWelcome();
    
    /**
     * @brief Affiche le menu principal
     */
    void showMenu();
    
    /**
     * @brief Gère une partie où le joueur devine le mot de l'IA
     */
    void playerGuessingRound();
    
    /**
     * @brief Gère une partie où l'IA devine le mot du joueur
     */
    void aiGuessingRound();
    
    /**
     * @brief Prépare une partie où le joueur devine le mot
     */
    void preparePlayerGuessingRound();
    
    /**
     * @brief Prépare une partie où l'IA devine le mot
     */
    void prepareAIGuessingRound();
    
    /**
     * @brief Configure le niveau de difficulté
     */
    void setDifficulty();
    
    /**
     * @brief Affiche les scores
     */
    void displayScore();
    
    /**
     * @brief Affiche l'historique des parties
     */
    void displayHistory();
    
    /**
     * @brief Demande au joueur s'il veut rejouer
     * @return true si le joueur veut rejouer, false sinon
     */
    bool askPlayAgain();
    
    /**
     * @brief Affiche le message de fin de jeu
     */
    void displayGoodbye();
    
    /**
     * @brief Récupère une entrée entière dans une plage donnée
     * @param min Valeur minimale acceptée
     * @param max Valeur maximale acceptée
     * @return L'entier saisi par l'utilisateur
     */
    int getIntInput(int min, int max);
    
    /**
     * @brief Vérifie si une question est valide
     * @param question La question à vérifier
     * @return true si la question est valide, false sinon
     */
    bool isValidQuestion(const std::string& question);
    
    /**
     * @brief Vérifie si deux questions sont similaires
     * @param q1 Première question
     * @param q2 Seconde question
     * @return true si les questions sont similaires, false sinon
     */
    bool similarQuestions(const std::string& q1, const std::string& q2);
    
    /**
     * @brief Affiche l'aide du jeu
     */
    void displayHelp();
    
    /**
     * @brief Active ou désactive le mode débogage
     */
    void toggleDebugMode();

    // Nouvelles fonctions pour améliorer le jeu
    std::string formatQuestion(const std::string& question);
    std::string cleanProposedWord(const std::string& word, const std::vector<std::string>& articles = {"le ", "la ", "les ", "un ", "une ", "des ", "l'", "d'", "du "});
    std::string generateFallbackQuestion();
    std::string normalizeWord(const std::string& word);
    void extractInformation(const std::string& question, const std::string& answer,
                          std::set<char>& confirmed_letters, std::set<char>& rejected_letters,
                          std::string& first_letter, int& word_length, bool& is_concrete,
                          bool is_guess, const std::string& proposed_word, std::vector<std::string>& rejected_words);
    std::string buildNextPrompt(const std::vector<std::string>& ai_questions,
                              const std::vector<std::string>& user_answers,
                              const std::set<char>& confirmed_letters,
                              const std::set<char>& rejected_letters,
                              const std::string& first_letter,
                              int word_length,
                              bool is_concrete,
                              const std::vector<std::string>& rejected_words,
                              int attempts,
                              int proposal_count);
};

#endif // DEVINETTE_HPP