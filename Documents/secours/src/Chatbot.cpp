#include "Chatbot.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <cpr/cpr.h>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <nlohmann/json.hpp>
#include <cstdlib>
#include <map>
#include <set>
#include <regex>

using json = nlohmann::json;

Chatbot::Chatbot(const std::string& api_key, const std::string& model, const std::string& server_url, bool debug_mode)
    : api_key(api_key), model(model), server_url(server_url), debug_mode(debug_mode), 
      gameEnded(false), first_display(true), is_thinking(false),
      is_connected(false), connection_tested(false),
      score(0), total_games(0), games_won(0) {
    initializeRNG();
    reset();
    chosen_word = "";  // S'assurer que chosen_word est initialisé à une chaîne vide
    chosen_category = "";
}

void Chatbot::initializeRNG() {
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    rng.seed(static_cast<unsigned int>(seed));
}

void Chatbot::reset() {
    gameEnded = false;
    first_display = true;
    is_thinking = false;
    // Ne pas réinitialiser is_connected et connection_tested ici
    chosen_word = "";  // Initialiser à une chaîne vide plutôt qu'à "Erreur"
    chosen_category = "";
    session_id.clear();
    context.clear();
    current_context.clear();
    initial_context.clear();
    last_error.clear();
    game_history.clear();
    message_history.clear();
    history.clear();
    reponses.clear();
    current_display.clear();
    
    // Nettoyer l'écran
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void Chatbot::thinkOfWord() {
    if (is_thinking) return;
    is_thinking = true;
    
    reset();
    
    // Maintenir un historique des mots déjà utilisés pour éviter les répétitions
    static std::set<std::string> used_words;
    
    // Liste de mots français courants par catégorie pour les cas où l'API échoue
    static const std::map<std::string, std::vector<std::string>> fallback_words = {
        {"Fruits", {"Pomme", "Banane", "Orange", "Fraise", "Kiwi", "Ananas", "Poire", "Cerise", "Abricot", "Pêche"}},
        {"Légumes", {"Carotte", "Poireau", "Tomate", "Oignon", "Courgette", "Aubergine", "Brocoli", "Épinard", "Radis", "Salade"}},
        {"Animaux", {"Chat", "Chien", "Lion", "Girafe", "Éléphant", "Tigre", "Ours", "Loup", "Renard", "Dauphin"}},
        {"Objets", {"Table", "Chaise", "Lampe", "Ordinateur", "Téléphone", "Livre", "Stylo", "Horloge", "Miroir", "Télévision"}},
        {"Villes", {"Paris", "Lyon", "Marseille", "Bordeaux", "Toulouse", "Lille", "Nantes", "Strasbourg", "Nice", "Montpellier"}},
        {"Pays", {"France", "Espagne", "Italie", "Allemagne", "Japon", "Canada", "Brésil", "Australie", "Maroc", "Suède"}},
        {"Sports", {"Football", "Tennis", "Natation", "Cyclisme", "Basket", "Rugby", "Volleyball", "Judo", "Athlétisme", "Boxe"}},
        {"Métiers", {"Médecin", "Professeur", "Ingénieur", "Cuisinier", "Pompier", "Policier", "Boulanger", "Architecte", "Pilote", "Jardinier"}}
    };
    
    // Génération d'une marque temporelle pour rendre chaque requête plus unique
    auto now = std::chrono::system_clock::now();
    auto time_str = std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count());
    
    // Création d'une graine aléatoire pour l'unicité
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 10000);
    int random_seed = dist(gen);
    
    // Demander à l'IA de choisir un mot avec des instructions qui favorisent l'aléatoire
    std::string prompt = std::string("IMPORTANCE CRITIQUE: Choisis un mot totalement aléatoire et unique pour un jeu de devinettes. ") +
        "C'est crucial que tu choisisses un mot qui ne soit PAS prévisible ou répétitif. " +
        "Utilise cette valeur aléatoire [" + std::to_string(random_seed) + time_str + "] pour sortir des schémas habituels. " +
        "Ne réponds qu'avec un objet JSON valide sous ce format exact :\n" +
        "{\n" +
        "  \"word\": \"[mot choisi]\",\n" +
        "  \"category\": \"[catégorie du mot]\"\n" +
        "}\n" +
        "CONSIGNES SPÉCIALES :\n" +
        "1. Le mot doit être UN SEUL substantif (pas de verbe, adjectif, expression ou phrase)\n" +
        "2. La catégorie doit être l'une des suivantes : Fruits, Légumes, Animaux, Objets, Villes, Pays, Sports, Métiers\n" +
        "3. Le mot DOIT exister réellement en français et être connu\n" +
        "4. Choisis un mot de difficulté moyenne (ni trop facile, ni trop obscur)\n" +
        "5. N'ajoute aucun commentaire, explication ou texte supplémentaire - UNIQUEMENT le JSON";
    
    std::string response = sendRequest(prompt);
    
    if (debug_mode) {
        std::cout << "Réponse brute: " << response << std::endl;
    }
    
    // Essayer de parser la réponse JSON
    bool parsing_success = false;
    try {
        // Extraire la partie JSON de la réponse
        std::regex json_pattern("\\{\\s*\"word\"\\s*:\\s*\"([^\"]+)\"\\s*,\\s*\"category\"\\s*:\\s*\"([^\"]+)\"\\s*\\}");
        std::smatch matches;
        if (std::regex_search(response, matches, json_pattern) && matches.size() >= 3) {
            chosen_word = matches[1].str();
            chosen_category = matches[2].str();
            parsing_success = true;
        } else {
            // Deuxième tentative avec un modèle JSON plus flexible
            nlohmann::json parsed;
            try {
                parsed = nlohmann::json::parse(response);
                if (parsed.contains("word") && parsed.contains("category")) {
                    chosen_word = parsed["word"].get<std::string>();
                    chosen_category = parsed["category"].get<std::string>();
                    parsing_success = true;
                }
            } catch (...) {
                // Échec du parsing JSON, continuer avec la récupération
            }
        }
    } catch (const std::exception& e) {
        if (debug_mode) {
            std::cerr << "Erreur lors du parsing: " << e.what() << std::endl;
        }
    }
    
    // Si le parsing a échoué, faire une seconde tentative avec un prompt plus strict
    if (!parsing_success || chosen_word.empty() || chosen_category.empty()) {
        std::string recovery_prompt = "URGENCE: Ta dernière réponse n'était pas dans le format valide. "
                                     "Réponds UNIQUEMENT avec cet exact format JSON, sans explication ni texte avant ou après:\n"
                                     "{\n"
                                     "  \"word\": \"[un seul mot simple en français qui existe réellement]\",\n"
                                     "  \"category\": \"[une seule catégorie: Fruits, Légumes, Animaux, Objets, Villes, Pays, Sports ou Métiers]\"\n"
                                     "}";
        
        std::string recovery_response = sendRequest(recovery_prompt);
        
        if (debug_mode) {
            std::cout << "Réponse de récupération: " << recovery_response << std::endl;
        }
        
        // Essayer de parser la réponse de récupération
        try {
            // Tenter d'extraire la partie JSON
            std::regex json_pattern("\\{\\s*\"word\"\\s*:\\s*\"([^\"]+)\"\\s*,\\s*\"category\"\\s*:\\s*\"([^\"]+)\"\\s*\\}");
            std::smatch matches;
            if (std::regex_search(recovery_response, matches, json_pattern) && matches.size() >= 3) {
                chosen_word = matches[1].str();
                chosen_category = matches[2].str();
                parsing_success = true;
            } else {
                // Deuxième tentative avec un modèle JSON plus flexible
                try {
                    nlohmann::json parsed = nlohmann::json::parse(recovery_response);
                    if (parsed.contains("word") && parsed.contains("category")) {
                        chosen_word = parsed["word"].get<std::string>();
                        chosen_category = parsed["category"].get<std::string>();
                        parsing_success = true;
                    }
                } catch (...) {
                    // Échec du parsing JSON, continuer avec la dernière tentative
                }
            }
        } catch (...) {
            // Échec de la récupération, passer à la stratégie finale
        }
    }
    
    // Validation finale - utiliser une liste de mots prédéfinis si nécessaire
    if (!parsing_success || chosen_word.empty() || chosen_category.empty() || 
        chosen_word.length() < 3 || // Mot trop court
        used_words.find(normalizeWord(chosen_word)) != used_words.end()) { // Mot déjà utilisé
        
        // Choisir une catégorie aléatoire
        std::vector<std::string> categories = {"Fruits", "Légumes", "Animaux", "Objets", "Villes", "Pays", "Sports", "Métiers"};
        std::uniform_int_distribution<> cat_dist(0, categories.size() - 1);
        chosen_category = categories[cat_dist(gen)];
        
        // Choisir un mot aléatoire dans cette catégorie
        const auto& words = fallback_words.at(chosen_category);
        std::uniform_int_distribution<> word_dist(0, words.size() - 1);
        
        // Essayer de trouver un mot qui n'a pas encore été utilisé
        int attempts = 0;
        do {
            chosen_word = words[word_dist(gen)];
            attempts++;
        } while (used_words.find(normalizeWord(chosen_word)) != used_words.end() && attempts < 20);
        
        // Si tous les mots ont été utilisés, réinitialiser la liste
        if (attempts >= 20) {
            used_words.clear();
        }
    }
    
    // Nettoyage final du mot et de la catégorie
    if (!chosen_word.empty()) {
        // Mettre la première lettre en majuscule et le reste en minuscules
        chosen_word[0] = std::toupper(chosen_word[0]);
        for (size_t i = 1; i < chosen_word.length(); ++i) {
            chosen_word[i] = std::tolower(chosen_word[i]);
        }
    } else {
        // Cas d'échec total, utiliser un mot par défaut
        chosen_word = "Ordinateur";
        chosen_category = "Objets";
    }
    
    // Normaliser la catégorie
    std::vector<std::string> valid_categories = {"Fruits", "Légumes", "Animaux", "Objets", "Villes", "Pays", "Sports", "Métiers"};
    std::string normalized_category = normalizeWord(chosen_category);
    bool category_valid = false;
    
    for (const auto& cat : valid_categories) {
        if (normalized_category.find(normalizeWord(cat)) != std::string::npos) {
            chosen_category = cat;
            category_valid = true;
            break;
        }
    }
    
    // Si la catégorie n'est pas valide, en attribuer une en fonction du mot
    if (!category_valid) {
        chosen_category = "Objets"; // Catégorie par défaut
    }
    
    // Ajouter le mot à la liste des mots utilisés
    used_words.insert(normalizeWord(chosen_word));
    
    if (debug_mode) {
        std::cout << "Mot choisi: " << chosen_word << ", Catégorie: " << chosen_category << std::endl;
    }
    
    // Initialiser les connaissances sur le mot
    initializeWordKnowledge();
    
    is_thinking = false;
}

void Chatbot::displayGameInterface() {
    // Vérifier l'état de connexion de l'API (utilise le cache)
    bool is_api_connected = isConnected();
    
    if (first_display) {
        // Nettoyer l'écran
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
        
        std::cout << "\n🎲 --- Mode: Devinez le mot de l'IA --- 🎲\n\n";
        
        // Afficher le mot uniquement en mode débogage et si le mot est valide
        if (debug_mode && !chosen_word.empty() && chosen_word != "Erreur") {
            std::cout << "Mot à deviner: " << chosen_word << "\n";
        } else if (debug_mode) {
            // Si on est en mode debug mais le mot n'est pas valide
            std::cout << "Mot en cours de sélection...\n";
        }
        
        std::cout << "Questions restantes: 15/15\n\n";
        std::cout << "=== Jeu de Devinettes ===\n";
        std::cout << "L'IA a choisi un mot dans la catégorie : " << chosen_category << "\n";
        std::cout << "Vous avez 15 questions pour le deviner.\n";
        std::cout << "Posez vos questions en français.\n";
        std::cout << "Commandes spéciales :\n";
        std::cout << "  - /reset : Réinitialiser le jeu\n";
        std::cout << "  - /stats : Afficher les statistiques\n";
        std::cout << "  - /quit : Quitter le jeu\n";
        std::cout << "  - trouve [mot] : Pour deviner le mot\n\n";
        
        // Afficher l'état de connexion en bas à droite
        if (is_api_connected) {
            // Code ANSI pour le texte vert
            std::cout << "\033[32mCONNEXION\033[0m";
        } else {
            // Code ANSI pour le texte rouge
            std::cout << "\033[31mHORS CONNEXION\033[0m";
        }
        std::cout << std::endl;
        
        first_display = false;
    } else {
        // Afficher l'historique des questions et réponses
        std::cout << "\n🎲 --- Mode: Devinez le mot de l'IA --- 🎲\n\n";
        
        // Afficher le mot uniquement en mode débogage et si le mot est valide
        if (debug_mode && !chosen_word.empty() && chosen_word != "Erreur") {
            std::cout << "Mot à deviner: " << chosen_word << "\n";
        } else if (debug_mode) {
            // Si on est en mode debug mais le mot n'est pas valide
            std::cout << "Mot en cours de sélection...\n";
        }
        
        std::cout << "Questions restantes: " << (15 - history.size()) << "/15\n\n";
        
        if (!history.empty()) {
            std::cout << "Historique des questions:\n";
            for (size_t i = 0; i < history.size(); ++i) {
                std::cout << "Q" << (i + 1) << ": " << history[i] << "\n";
                if (i < reponses.size()) {
                    std::cout << "R" << (i + 1) << ": " << reponses[i] << "\n";
                }
            }
            std::cout << "\n";
        }
        
        // Afficher l'état de connexion en bas à droite
        std::cout << "\n";
        if (is_api_connected) {
            // Code ANSI pour le texte vert
            std::cout << "\033[32mCONNEXION\033[0m";
        } else {
            // Code ANSI pour le texte rouge
            std::cout << "\033[31mHORS CONNEXION\033[0m";
        }
        std::cout << "\n\n";
        
        std::cout << "Question " << (history.size() + 1) << "/15: ";
    }
}

void Chatbot::setupGameContext() {
    auto now = std::chrono::system_clock::now();
    auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
    session_id = std::to_string(now_ms.count());

    initial_context = "Je suis un assistant qui joue à un jeu de devinettes. "
                     "J'ai choisi le mot '" + chosen_word + "' dans la catégorie '" + 
                     chosen_category + "'. Je dois répondre aux questions du joueur "
                     "en gardant ce mot secret.";
    context = initial_context;
}

std::string Chatbot::ask(const std::string& question) {
    if (question == "/reset") {
        reset();
        thinkOfWord();
        return "Nouvelle partie commencée !";
    }
    if (gameEnded) {
        return "Le jeu est terminé. Utilisez /reset pour recommencer.";
    }
    if (history.size() >= 15) {
        gameEnded = true;
        total_games++;
        return "Partie terminée ! Le mot était '" + chosen_word + "'.";
    }
    if (isSpecialCommand(question)) {
        return handleSpecialCommand(question);
    }

    // Vérifier si la question est vide
    if (question.empty() || question.find_first_not_of(" \t\n\r") == std::string::npos) {
        return "Veuillez poser une question valide.";
    }

    // Vérifier si le joueur propose directement le mot à deviner
    std::string normalized_question = normalizeWord(question);
    std::string normalized_word = normalizeWord(chosen_word);
    
    // Vérification plus stricte pour détecter si le joueur a deviné le mot
    // Cas 1: La question contient exactement le mot à deviner (avec ou sans ponctuation)
    bool exact_match = (normalized_question == normalized_word || 
                       normalized_question == normalized_word + "?" ||
                       normalized_question == normalized_word + " ?");
    
    // Cas 2: La question est du type "est-ce que c'est [mot]?" ou "c'est [mot]?"
    bool is_guess_question = false;
    if (normalized_question.find("cest ") != std::string::npos || 
        normalized_question.find("est ce que") != std::string::npos ||
        normalized_question.find("est-ce que") != std::string::npos ||
        normalized_question.find("est ce") != std::string::npos ||
        normalized_question.find("est-ce") != std::string::npos ||
        normalized_question.find("sagit de") != std::string::npos ||
        normalized_question.find("sagit du") != std::string::npos) {
        
        is_guess_question = (normalized_question.find(normalized_word) != std::string::npos);
    }
    
    // Cas 3: La question est simplement le mot à deviner avec des variations mineures
    bool contains_word = false;
    if (normalized_question.length() <= normalized_word.length() + 5) {
        // Calculer la distance de Levenshtein entre la question et le mot
        int distance = levenshteinDistance(normalized_question, normalized_word);
        // Si la distance est faible, considérer que c'est une tentative de deviner le mot
        contains_word = (distance <= 2); // Tolérer jusqu'à 2 caractères différents
    }
    
    if (exact_match || is_guess_question || contains_word) {
        games_won++;
        total_games++;
        score++;
        gameEnded = true;
        return "Oui, VICTOIRE ! Le mot était bien '" + chosen_word + "'. Félicitations !";
    }

    std::string clean_question = cleanInputQuestion(question);
    std::string history_context = buildHistoryContext();
    std::string response = processQuestion(clean_question, history_context);

    // Ajout à l'historique
    history.push_back(question);
    reponses.push_back(response);

    // Si l'IA a détecté une victoire ou une défaite
    if (response.find("VICTOIRE") != std::string::npos || 
        response.find("DÉFAITE") != std::string::npos) {
        gameEnded = true;
        return response;
    }

    // Afficher l'interface mise à jour avec l'historique
    displayGameInterface();

    // Retourner simplement la réponse
    return response;
}

// Nouvelle fonction pour calculer la distance de Levenshtein (distance d'édition) entre deux chaînes
int Chatbot::levenshteinDistance(const std::string& s1, const std::string& s2) const {
    // Optimisation: si les chaînes sont identiques, la distance est 0
    if (s1 == s2) return 0;
    
    // Optimisation: si l'une des chaînes est vide, la distance est la longueur de l'autre
    if (s1.empty()) return s2.length();
    if (s2.empty()) return s1.length();
    
    // Optimisation: si les longueurs diffèrent de plus de 3, les mots sont probablement différents
    if (std::abs(static_cast<int>(s1.length() - s2.length())) > 3) {
        return std::max(s1.length(), s2.length());
    }
    
    // Créer deux vecteurs pour stocker les distances
    const size_t len1 = s1.length();
    const size_t len2 = s2.length();
    
    std::vector<int> prev_row(len2 + 1);
    std::vector<int> curr_row(len2 + 1);
    
    // Initialiser la première ligne
    for (size_t j = 0; j <= len2; ++j) {
        prev_row[j] = static_cast<int>(j);
    }
    
    // Remplir la matrice
    for (size_t i = 0; i < len1; ++i) {
        curr_row[0] = static_cast<int>(i + 1);
        
        for (size_t j = 0; j < len2; ++j) {
            // Calculer les coûts
            int deletion_cost = prev_row[j + 1] + 1;
            int insertion_cost = curr_row[j] + 1;
            int substitution_cost = prev_row[j] + (s1[i] != s2[j] ? 1 : 0);
            
            // Prendre le minimum des trois coûts
            curr_row[j + 1] = std::min({deletion_cost, insertion_cost, substitution_cost});
            
            // Optimisation: considérer la transposition (échange de deux caractères adjacents)
            if (i > 0 && j > 0 && s1[i] == s2[j - 1] && s1[i - 1] == s2[j]) {
                curr_row[j + 1] = std::min(curr_row[j + 1], prev_row[j - 1] + 1);
            }
        }
        
        // Échanger les lignes pour la prochaine itération
        prev_row.swap(curr_row);
    }
    
    // Le résultat final se trouve dans prev_row après le dernier échange
    return prev_row[len2];
}

bool Chatbot::isSpecialCommand(const std::string& question) {
    return question == "/reset" || question == "/stats" || question == "/quit";
}

std::string Chatbot::handleSpecialCommand(const std::string& command) {
    if (command == "/stats") {
        displayGameStats();
        return "";
    }
    else if (command == "/quit") {
        displayFinalStats();
        gameEnded = true;
        return "Merci d'avoir joué !";
    }
    return "";
}

void Chatbot::displayGameStats() {
    if (gameEnded) {
        return;  // Ne pas afficher les stats si la partie est terminée
    }

    std::cout << "\n📊 Statistiques de la partie:\n";
    std::cout << "   Tentatives restantes: " << (15 - history.size()) << "\n";
    std::cout << "   Questions posées: " << history.size() << "\n";
    std::cout << "   Score actuel: " << score << " point(s)\n";
    std::cout << "   Parties gagnées: " << games_won << "/" << total_games << "\n\n";

    if (!history.empty()) {
        std::cout << "📜 Historique des dernières questions:\n";
        for (size_t i = 0; i < history.size(); ++i) {
            std::cout << "   Q: " << history[i] << "\n";
            if (i < reponses.size()) {
                std::cout << "   R: " << reponses[i] << "\n";
            }
        }
        std::cout << "\n";
    }
}

std::string Chatbot::cleanInputQuestion(const std::string& question) {
    std::string cleaned = question;
    std::transform(cleaned.begin(), cleaned.end(), cleaned.begin(), ::tolower);
    return cleaned;
}

std::string Chatbot::buildHistoryContext() {
    if (history.empty()) {
        return "";
    }

    std::stringstream ss;
    ss << "Historique des questions et réponses :\n";
    for (size_t i = 0; i < history.size(); ++i) {
        ss << "Q" << (i + 1) << ": " << history[i] << "\n";
        if (i < reponses.size()) {
            ss << "R" << (i + 1) << ": " << reponses[i] << "\n";
        }
    }
    ss << "\nInstructions pour l'analyse :\n";
    ss << "1. Vérifiez la cohérence entre les questions\n";
    ss << "2. Assurez-vous que les réponses ne se contredisent pas\n";
    ss << "3. Prenez en compte le contexte des questions précédentes\n";
    return ss.str();
}

bool Chatbot::similarQuestions(const std::string& q1, const std::string& q2) {
    // Normaliser les deux questions
    std::string n1 = normalizeWord(q1);
    std::string n2 = normalizeWord(q2);
    
    // Extraire les mots significatifs de chaque question
    std::vector<std::string> words1;
    std::istringstream iss1(n1);
    std::string word;
    while (iss1 >> word) {
        if (word.length() > 3) { // Ignorer les mots courts
            words1.push_back(word);
        }
    }
    
    std::vector<std::string> words2;
    std::istringstream iss2(n2);
    while (iss2 >> word) {
        if (word.length() > 3) { // Ignorer les mots courts
            words2.push_back(word);
        }
    }
    
    // Compter les mots communs
    int common_words = 0;
    for (const auto& word : words1) {
        if (n2.find(word) != std::string::npos) {
            common_words++;
        }
    }
    
    // Mots spécifiques qui indiquent des questions sur les mêmes attributs
    std::vector<std::pair<std::string, std::string>> related_attributes = {
        {"rouge", "couleur"}, {"bleu", "couleur"}, {"vert", "couleur"}, {"jaune", "couleur"}, {"noir", "couleur"},
        {"blanc", "couleur"}, {"orange", "couleur"}, {"violet", "couleur"}, {"marron", "couleur"}, {"gris", "couleur"},
        {"grand", "taille"}, {"petit", "taille"}, {"moyen", "taille"}, {"enorme", "taille"}, {"minuscule", "taille"},
        {"rond", "forme"}, {"carre", "forme"}, {"triangulaire", "forme"}, {"ovale", "forme"}, {"rectangulaire", "forme"},
        {"mange", "usage"}, {"boit", "usage"}, {"utilise", "usage"}, {"sert", "usage"}, {"joue", "usage"},
        {"animal", "categorie"}, {"fruit", "categorie"}, {"legume", "categorie"}, {"objet", "categorie"}, {"ville", "categorie"},
        {"pays", "categorie"}, {"sport", "categorie"}, {"metier", "categorie"}
    };
    
    // Vérifier si les questions portent sur des attributs liés
    bool related_attribute_questions = false;
    
    for (const auto& pair : related_attributes) {
        bool attr1_in_q1 = n1.find(pair.first) != std::string::npos;
        bool attr1_in_q2 = n2.find(pair.first) != std::string::npos;
        bool attr2_in_q1 = n1.find(pair.second) != std::string::npos;
        bool attr2_in_q2 = n2.find(pair.second) != std::string::npos;
        
        // Si les deux questions contiennent le même attribut spécifique
        if ((attr1_in_q1 && attr1_in_q2) || 
            // Ou si les deux questions parlent de la même catégorie d'attribut
            (attr2_in_q1 && attr2_in_q2) ||
            // Ou si une question contient l'attribut spécifique et l'autre la catégorie
            (attr1_in_q1 && attr2_in_q2) || (attr2_in_q1 && attr1_in_q2)) {
            related_attribute_questions = true;
            break;
        }
    }
    
    // Vérifier les questions de type oui/non qui sont formulées différemment mais ont le même sens
    bool similar_structure = false;
    std::vector<std::string> question_patterns = {
        "est", "est-ce", "est ce", "est-il", "est il", "est-elle", "est elle", 
        "a-t-il", "a t il", "a-t-elle", "a t elle", "peut", "peut-on", "peut on"
    };
    
    for (const auto& pattern : question_patterns) {
        if ((n1.find(pattern) != std::string::npos && n2.find(pattern) != std::string::npos)) {
            similar_structure = true;
            break;
        }
    }
    
    // Calculer le pourcentage de mots communs pour la première question
    double similarity_ratio1 = (words1.size() > 0) ? 
                              static_cast<double>(common_words) / words1.size() : 0.0;
    
    // Calculer le nombre de mots communs de la deuxième question vers la première
    int common_words2 = 0;
    for (const auto& word : words2) {
        if (n1.find(word) != std::string::npos) {
            common_words2++;
        }
    }
    
    // Calculer le pourcentage de mots communs pour la deuxième question
    double similarity_ratio2 = (words2.size() > 0) ? 
                              static_cast<double>(common_words2) / words2.size() : 0.0;
    
    // Prendre le ratio le plus élevé pour la décision finale
    double max_similarity = std::max(similarity_ratio1, similarity_ratio2);
    
    // Si plus de 60% des mots significatifs sont communs, ou si les questions portent sur des attributs liés
    // et ont une structure similaire avec au moins 30% de mots communs
    return (max_similarity > 0.6) || 
           (related_attribute_questions && similar_structure && max_similarity > 0.3);
}

bool Chatbot::detectContradiction(const std::string& question, const std::string& proposed_answer) {
    std::string normalized_question = normalizeWord(question);
    std::string normalized_answer = normalizeWord(proposed_answer);
    
    // Vérifier les contradictions avec l'historique des questions/réponses
    for (size_t i = 0; i < history.size() && i < reponses.size(); ++i) {
        std::string prev_question = normalizeWord(history[i]);
        std::string prev_answer = normalizeWord(reponses[i]);
        
        // Si les questions sont identiques ou très similaires
        if (similarQuestions(prev_question, normalized_question)) {
            // Les réponses devraient être cohérentes
            if ((prev_answer == "oui" && normalized_answer == "non") || 
                (prev_answer == "non" && normalized_answer == "oui")) {
    if (debug_mode) {
                    std::cout << "Contradiction détectée: même question, réponses différentes" << std::endl;
                    std::cout << "Question précédente: " << history[i] << " -> " << reponses[i] << std::endl;
                    std::cout << "Question actuelle: " << question << " -> " << proposed_answer << std::endl;
                }
                return true;
            }
        }
        
        // Si les questions sont des négations l'une de l'autre
        // Vérifier directement si une question contient des mots de négation
            bool q1_has_negation = (prev_question.find("ne ") != std::string::npos) || 
                             (prev_question.find("n'") != std::string::npos) ||
                                  (prev_question.find("pas ") != std::string::npos) ||
                                  (prev_question.find("jamais") != std::string::npos);
            
            bool q2_has_negation = (normalized_question.find("ne ") != std::string::npos) || 
                              (normalized_question.find("n'") != std::string::npos) ||
                                  (normalized_question.find("pas ") != std::string::npos) ||
                                  (normalized_question.find("jamais") != std::string::npos);
            
        // Considérer les questions comme similaires si elles partagent beaucoup de mots communs
        if (similarQuestions(prev_question, normalized_question)) {
            // Si une question a une négation et l'autre non
            if (q1_has_negation != q2_has_negation) {
                // Les réponses devraient être opposées
                if ((prev_answer == "oui" && normalized_answer == "oui") || 
                    (prev_answer == "non" && normalized_answer == "non")) {
    if (debug_mode) {
                        std::cout << "Contradiction détectée: questions opposées, mêmes réponses" << std::endl;
                        std::cout << "Question précédente: " << history[i] << " -> " << reponses[i] << std::endl;
                        std::cout << "Question actuelle: " << question << " -> " << proposed_answer << std::endl;
                }
                return true;
                }
            }
            // Si les deux questions ont ou n'ont pas de négation
            else {
                // Les réponses devraient être cohérentes
                if ((prev_answer == "oui" && normalized_answer == "non") || 
                    (prev_answer == "non" && normalized_answer == "oui")) {
            if (debug_mode) {
                        std::cout << "Contradiction détectée: questions similaires, réponses différentes" << std::endl;
                        std::cout << "Question précédente: " << history[i] << " -> " << reponses[i] << std::endl;
                        std::cout << "Question actuelle: " << question << " -> " << proposed_answer << std::endl;
            }
                    return true;
                }
            }
        }
    }

    return false;
}

std::string Chatbot::processQuestion(const std::string& question, const std::string& history_context)
{
    // Si la question est vide, demander une question valide
    if (question.empty() || question.find_first_not_of(" \t\n\r") == std::string::npos) {
        return "Veuillez poser une question valide.";
    }

    // Gestion de la victoire - Détecter si le joueur essaie de deviner le mot
    std::string normalized_question = normalizeWord(question);
    std::string normalized_word = normalizeWord(chosen_word);
    
    // Vérifier si le joueur propose le mot directement (avec ou sans point d'interrogation)
    if (normalized_question == normalized_word || 
        normalized_question == normalized_word + "?" ||
        normalized_question == normalized_word + " ?") {
        games_won++;
        total_games++;
        score++;
        gameEnded = true;
        return "Oui, VICTOIRE ! Le mot était bien '" + chosen_word + "'. Félicitations !";
    }
    
    // Vérifier si la question est une tentative de deviner le mot
    if (normalized_question.find("cest") != std::string::npos || 
        normalized_question.find("est-ce") != std::string::npos ||
        normalized_question.find("est ce") != std::string::npos ||
        normalized_question.find("sagit") != std::string::npos) {
        
        // Vérifier si le mot est présent dans la question
        if (normalized_question.find(normalized_word) != std::string::npos) {
            // Le joueur a trouvé le mot
            games_won++;
            total_games++;
            score++;
            gameEnded = true;
            return "Oui, VICTOIRE ! Le mot était bien '" + chosen_word + "'. Félicitations !";
        }
    }
    
    // Construction du prompt pour l'IA
    std::string prompt = "Tu es un assistant pour un jeu de devinettes où le joueur doit deviner un mot. ";
    prompt += "Le mot à deviner est '" + chosen_word + "' dans la catégorie '" + chosen_category + "'. ";
    prompt += "Tu dois répondre à la question du joueur par 'Oui' ou 'Non' uniquement.\n\n";
    
    // Ajouter l'historique des questions/réponses
    if (!history.empty()) {
        prompt += "Historique des questions et réponses:\n";
        for (size_t i = 0; i < history.size() && i < reponses.size(); ++i) {
            prompt += "Q" + std::to_string(i+1) + ": \"" + history[i] + "\"\n";
            prompt += "R" + std::to_string(i+1) + ": " + reponses[i] + "\n";
        }
        prompt += "\n";
    }
    
    prompt += "Question actuelle: \"" + question + "\"\n\n"
            + "INSTRUCTIONS IMPORTANTES:\n"
            + "1. Réponds UNIQUEMENT par le mot 'Oui' ou le mot 'Non' (avec la première lettre majuscule).\n"
            + "2. Ne donne AUCUNE explication, justification ou détail supplémentaire.\n"
            + "3. Assure-toi que ta réponse est cohérente avec les réponses précédentes.\n"
            + "4. Réponds uniquement en fonction des caractéristiques réelles et factuelles du mot '" + chosen_word + "'.\n";
    
    // Envoyer la requête à l'IA
    std::string response = sendRequest(prompt);
    
    // Nettoyer la réponse pour extraire uniquement "Oui" ou "Non"
    std::string cleaned_response = response;
    
    // Supprimer les espaces au début et à la fin
    cleaned_response.erase(0, cleaned_response.find_first_not_of(" \t\n\r"));
    cleaned_response.erase(cleaned_response.find_last_not_of(" \t\n\r") + 1);
    
    // Vérifier si la réponse contient "Oui" ou "Non"
    if (cleaned_response.find("Oui") != std::string::npos || 
        cleaned_response.find("oui") != std::string::npos) {
        return "Oui";
    } else if (cleaned_response.find("Non") != std::string::npos || 
               cleaned_response.find("non") != std::string::npos) {
        return "Non";
    }
    
    // Si la réponse n'est pas clairement "Oui" ou "Non", faire une seconde tentative
    std::string direct_prompt = "Pour la question suivante: \"" + question + "\" concernant le mot '" + chosen_word + 
                              "', réponds UNIQUEMENT par 'Oui' ou 'Non'. Aucune explication, juste le mot.";
    
    std::string second_response = sendRequest(direct_prompt);
    cleaned_response = second_response;
    cleaned_response.erase(0, cleaned_response.find_first_not_of(" \t\n\r"));
    cleaned_response.erase(cleaned_response.find_last_not_of(" \t\n\r") + 1);
    
    if (cleaned_response.find("Oui") != std::string::npos || 
        cleaned_response.find("oui") != std::string::npos) {
        return "Oui";
    } else if (cleaned_response.find("Non") != std::string::npos || 
               cleaned_response.find("non") != std::string::npos) {
        return "Non";
    }
    
    // Si on ne peut toujours pas déterminer clairement, faire une troisième tentative
    // avec une instruction encore plus claire
    std::string final_prompt = "IMPORTANT: Pour la question \"" + question + "\" à propos du mot '" + chosen_word + 
                             "', tu DOIS répondre UNIQUEMENT par le mot 'Oui' ou le mot 'Non', sans aucun autre texte.";
    
    std::string final_response = sendRequest(final_prompt);
    cleaned_response = final_response;
    cleaned_response.erase(0, cleaned_response.find_first_not_of(" \t\n\r"));
    cleaned_response.erase(cleaned_response.find_last_not_of(" \t\n\r") + 1);
    
    if (cleaned_response.find("Oui") != std::string::npos || 
        cleaned_response.find("oui") != std::string::npos) {
        return "Oui";
    } else if (cleaned_response.find("Non") != std::string::npos || 
               cleaned_response.find("non") != std::string::npos) {
            return "Non";
        }
        
    // Si toujours rien, utiliser une valeur par défaut
            return "Non";
}

bool Chatbot::areSimilarWords(const std::string& word1, const std::string& word2) const {
    // Si les mots sont identiques, ils sont similaires
    if (word1 == word2) return true;
    
    // Normaliser les mots pour la comparaison
    std::string norm1 = normalizeWord(word1);
    std::string norm2 = normalizeWord(word2);
    
    // Si les mots normalisés sont identiques, ils sont similaires
    if (norm1 == norm2) return true;
    
    // Calculer la distance de Levenshtein entre les mots normalisés
    int distance = levenshteinDistance(norm1, norm2);
    
    // Définir un seuil adaptatif basé sur la longueur des mots
    int threshold = std::min(norm1.length(), norm2.length()) / 3;
    if (threshold < 1) threshold = 1;
    if (threshold > 3) threshold = 3;
    
    // Si la distance est inférieure ou égale au seuil, les mots sont considérés comme similaires
    if (distance <= threshold) return true;
    
    // Vérifier les préfixes communs (utile pour les mots avec des terminaisons différentes)
    int common_prefix_length = 0;
    int min_length = std::min(norm1.length(), norm2.length());
    for (int i = 0; i < min_length; ++i) {
        if (norm1[i] == norm2[i]) {
            common_prefix_length++;
        } else {
            break;
        }
    }
    
    // Si le préfixe commun est assez long, les mots sont probablement similaires
    if (common_prefix_length >= min_length * 0.7) return true;
    
    // Vérifier les suffixes communs (utile pour les mots avec des préfixes différents)
    int common_suffix_length = 0;
    for (int i = 0; i < min_length; ++i) {
        if (norm1[norm1.length() - 1 - i] == norm2[norm2.length() - 1 - i]) {
            common_suffix_length++;
        } else {
            break;
        }
    }
    
    // Si le suffixe commun est assez long, les mots sont probablement similaires
    if (common_suffix_length >= min_length * 0.7) return true;
    
    // Vérifier si l'un des mots est un sous-ensemble de l'autre (cas des abréviations)
    if ((norm1.length() < norm2.length() && norm2.find(norm1) != std::string::npos) ||
        (norm2.length() < norm1.length() && norm1.find(norm2) != std::string::npos)) {
        return true;
    }
    
    // Vérifier les synonymes et associations courantes
    static const std::map<std::string, std::vector<std::string>> synonym_map = {
        {"animal", {"bete", "creature", "faune", "bestiole"}},
        {"oiseau", {"volatile", "aviaire"}},
        {"poisson", {"aquatique", "marin"}},
        {"chat", {"felin", "matou", "minet"}},
        {"chien", {"canin", "toutou", "clebs"}},
        {"poulet", {"volaille", "poule", "coq", "gallinace"}},
        {"poussin", {"poulette", "petit", "bebe poulet"}},
        {"vache", {"bovine", "bovin"}},
        {"veau", {"petit vache", "bebe vache"}},
        {"chiot", {"petit chien", "bebe chien"}},
        {"chaton", {"petit chat", "bebe chat"}},
        {"fruit", {"produit", "recolte"}},
        {"legume", {"vegetal", "plante"}},
        {"vehicule", {"transport", "engin"}},
        {"voiture", {"auto", "automobile", "bagnole"}},
        {"maison", {"habitation", "demeure", "logement"}},
        {"arbre", {"plante", "vegetal"}},
        {"fleur", {"plante", "vegetal"}},
        {"enfant", {"petit", "bebe", "jeune", "descendant"}},
        {"parent", {"pere", "mere", "geniteur"}},
        {"grand", {"enorme", "immense", "vaste", "etendu"}},
        {"petit", {"minuscule", "miniature", "minus", "nain"}},
        {"manger", {"consommer", "deguster", "avaler", "ingerer"}},
        {"boire", {"consommer", "absorber", "ingerer"}},
        {"aimer", {"adorer", "apprecier", "affectionner"}},
        {"detester", {"hair", "abhorrer", "execrer"}},
        {"courir", {"sprinter", "galoper", "filer"}},
        {"marcher", {"cheminer", "avancer", "progresser"}},
        {"nager", {"flotter", "barboter", "patauger"}},
        {"voler", {"planer", "survoler", "flotter"}},
        {"parler", {"discuter", "converser", "bavarder"}},
        {"chanter", {"fredonner", "entonner", "vocaliser"}},
        {"dormir", {"sommeiller", "reposer", "assoupir"}},
        {"jouer", {"amuser", "divertir", "recreer"}},
        {"travailler", {"besogner", "oeuvrer", "operer"}},
        {"etudier", {"apprendre", "reviser", "potasser"}}
    };
    
    // Vérifier si les mots sont des synonymes
    auto it1 = synonym_map.find(norm1);
    if (it1 != synonym_map.end()) {
        for (const auto& synonym : it1->second) {
            if (areSimilarWords(norm2, synonym)) return true;
        }
    }
    
    auto it2 = synonym_map.find(norm2);
    if (it2 != synonym_map.end()) {
        for (const auto& synonym : it2->second) {
            if (areSimilarWords(norm1, synonym)) return true;
        }
    }
    
    // Vérifier les erreurs courantes de frappe et de prononciation
    static const std::vector<std::pair<std::string, std::string>> common_errors = {
        {"ai", "e"}, {"ei", "ai"}, {"au", "o"}, {"eau", "o"}, {"eu", "e"},
        {"ou", "u"}, {"ch", "sh"}, {"ph", "f"}, {"th", "t"}, {"qu", "k"},
        {"c", "k"}, {"c", "s"}, {"s", "c"}, {"g", "j"}, {"j", "g"},
        {"an", "en"}, {"en", "an"}, {"in", "un"}, {"un", "in"}, {"on", "om"},
        {"m", "n"}, {"n", "m"}, {"b", "p"}, {"p", "b"}, {"d", "t"},
        {"t", "d"}, {"g", "c"}, {"c", "g"}, {"v", "f"}, {"f", "v"},
        {"z", "s"}, {"s", "z"}, {"ch", "j"}, {"j", "ch"}, {"oi", "wa"},
        {"oin", "win"}, {"ui", "wi"}, {"ien", "yin"}, {"ail", "ay"}, {"eil", "ey"}
    };
    
    // Créer des variantes avec des erreurs courantes et vérifier si elles correspondent
    for (const auto& error : common_errors) {
        std::string variant1 = norm1;
        size_t pos = 0;
        while ((pos = variant1.find(error.first, pos)) != std::string::npos) {
            std::string new_variant = variant1;
            new_variant.replace(pos, error.first.length(), error.second);
            if (new_variant == norm2 || levenshteinDistance(new_variant, norm2) <= threshold) {
                return true;
            }
            pos += error.first.length();
        }
        
        std::string variant2 = norm2;
        pos = 0;
        while ((pos = variant2.find(error.first, pos)) != std::string::npos) {
            std::string new_variant = variant2;
            new_variant.replace(pos, error.first.length(), error.second);
            if (new_variant == norm1 || levenshteinDistance(new_variant, norm1) <= threshold) {
                return true;
            }
            pos += error.first.length();
        }
    }
    
    // Si aucune des méthodes précédentes n'a trouvé de similarité, les mots ne sont pas similaires
    return false;
}

std::string Chatbot::guess(const std::string& last_answer) {
    // Ajouter la dernière réponse à l'historique
    if (!history.empty()) {
        reponses.push_back(last_answer);
    }
    
    // Vérifier si l'utilisateur indique que l'IA a trouvé le mot
    std::string normalized_answer = normalizeWord(last_answer);
    if (normalized_answer.find("trouve") != std::string::npos || 
        normalized_answer.find("gagne") != std::string::npos || 
        normalized_answer.find("correct") != std::string::npos || 
        normalized_answer.find("bravo") != std::string::npos || 
        normalized_answer.find("oui cest ca") != std::string::npos ||
        normalized_answer.find("cest ca") != std::string::npos ||
        normalized_answer.find("cest bien ca") != std::string::npos ||
        normalized_answer.find("cest exact") != std::string::npos) {
        
        return handleVictory();
    }
    
    // Construire un prompt détaillé pour guider le modèle LLM avec une stratégie claire
    std::string prompt = "Tu es une IA jouant à un jeu de devinettes où tu dois deviner un mot auquel l'utilisateur pense. "
                         "Tu dois suivre une stratégie méthodique pour identifier ce mot.\n\n"
                         "RÈGLES STRICTES À SUIVRE:\n"
                         "1. Pose des questions auxquelles on peut répondre par OUI ou NON\n"
                         "2. Ne fais JAMAIS référence à d'autres mots que celui que l'utilisateur pense\n"
                         "3. Ne propose JAMAIS un mot qui a déjà été rejeté\n"
                         "4. Si une question sur une lettre reçoit une réponse négative, cette lettre est définitivement absente du mot\n"
                         "5. Évite de poser deux fois la même question\n\n"
                         "Voici l'historique des questions et réponses jusqu'à présent:\n\n";
    
    // Ajouter l'historique des échanges
    for (size_t i = 0; i < history.size() && i < reponses.size(); ++i) {
            prompt += "Question " + std::to_string(i+1) + ": " + history[i] + "\n";
        prompt += "Réponse " + std::to_string(i+1) + ": " + reponses[i] + "\n\n";
    }
    
    // Analyser l'historique pour extraire les informations déjà connues
    std::set<char> confirmed_letters;
    std::set<char> rejected_letters;
    std::map<int, std::set<char>> position_letters; // Lettres confirmées à des positions spécifiques
    std::map<int, std::set<char>> not_position_letters; // Lettres qui ne sont pas à certaines positions
    std::string first_letter = "";
    int word_length = -1;
    bool is_concrete = false;
    bool is_animal = false;
    bool is_object = false;
    bool is_edible = false;
    std::set<std::string> rejected_words; // Mots déjà proposés et rejetés
    std::set<std::string> asked_questions; // Questions déjà posées
    int proposal_count = 0; // Nombre de propositions déjà faites
    
    for (size_t i = 0; i < history.size() && i < reponses.size(); ++i) {
        std::string q = normalizeWord(history[i]);
        std::string r = normalizeWord(reponses[i]);
        bool is_yes = (r.find("oui") != std::string::npos);
        bool is_no = (r.find("non") != std::string::npos);
        
        // Ajouter la question à l'ensemble des questions posées
        asked_questions.insert(q);
        
        // Extraire les informations sur les lettres
        if (q.find("contient") != std::string::npos && q.find("lettre") != std::string::npos) {
            for (char c = 'a'; c <= 'z'; c++) {
                if (q.find(std::string(1, c)) != std::string::npos) {
                    if (is_yes) {
                        confirmed_letters.insert(c);
                    } else if (is_no) {
                        rejected_letters.insert(c);
                    }
                }
            }
        }
        
        // Extraire les informations sur la position des lettres
        if (q.find("commence par") != std::string::npos) {
            for (char c = 'a'; c <= 'z'; c++) {
                if (q.find(std::string(1, c)) != std::string::npos) {
                    if (is_yes) {
                        first_letter = std::string(1, c);
                        position_letters[0].insert(c);
                    } else if (is_no) {
                        not_position_letters[0].insert(c);
                    }
                }
            }
        }
        
        // Extraire les informations sur la longueur du mot
        if (q.find("longueur") != std::string::npos || q.find("lettres") != std::string::npos) {
            for (int len = 2; len <= 15; len++) {
                std::string len_str = std::to_string(len);
                if (q.find(len_str) != std::string::npos) {
                    if (is_yes) {
                        word_length = len;
                    }
                    break;
                }
            }
        }
        
        // Extraire les informations sur la nature du mot
        if (q.find("concret") != std::string::npos) {
            is_concrete = is_yes;
        }
            if (q.find("animal") != std::string::npos) {
            is_animal = is_yes;
            }
            if (q.find("objet") != std::string::npos) {
            is_object = is_yes;
        }
        if (q.find("manger") != std::string::npos || q.find("comestible") != std::string::npos || q.find("aliment") != std::string::npos) {
            is_edible = is_yes;
        }
        
        // Détecter les propositions de mots et les réponses
        if (q.find("je pense que c'est") != std::string::npos || 
            q.find("est-ce que c'est") != std::string::npos ||
            q.find("est ce que c'est") != std::string::npos ||
            q.find("s'agit-il de") != std::string::npos ||
            q.find("s'agit-il du mot") != std::string::npos) {
            
            // Extraire le mot proposé
            std::string proposed_word = "";
            size_t pos = q.find("je pense que c'est");
            if (pos != std::string::npos) {
                proposed_word = q.substr(pos + 19); // Longueur de "je pense que c'est "
            } else {
                pos = q.find("est-ce que c'est");
                if (pos != std::string::npos) {
                    proposed_word = q.substr(pos + 16); // Longueur de "est-ce que c'est "
                } else {
                    pos = q.find("est ce que c'est");
                    if (pos != std::string::npos) {
                        proposed_word = q.substr(pos + 16); // Longueur de "est ce que c'est "
                    } else {
                        pos = q.find("s'agit-il de");
                        if (pos != std::string::npos) {
                            proposed_word = q.substr(pos + 12); // Longueur de "s'agit-il de "
                        } else {
                            pos = q.find("s'agit-il du mot");
                            if (pos != std::string::npos) {
                                proposed_word = q.substr(pos + 16); // Longueur de "s'agit-il du mot "
                            }
                        }
                    }
                }
            }
            
            // Nettoyer le mot proposé
            if (!proposed_word.empty()) {
                // Supprimer les caractères spéciaux et la ponctuation
                proposed_word.erase(std::remove_if(proposed_word.begin(), proposed_word.end(), 
                                                 [](char c) { return c == '?' || c == '.' || c == '\'' || c == '"'; }), 
                                  proposed_word.end());
                
                // Supprimer les espaces au début et à la fin
                while (!proposed_word.empty() && std::isspace(proposed_word.front())) {
                    proposed_word.erase(0, 1);
                }
                while (!proposed_word.empty() && std::isspace(proposed_word.back())) {
                    proposed_word.pop_back();
                }
                
                // Si la réponse est non, ajouter à la liste des mots rejetés
                if (is_no) {
                    rejected_words.insert(proposed_word);
                }
                
                proposal_count++;
            }
        }
    }
    
    // Ajouter les informations connues au prompt
    prompt += "INFORMATIONS CONNUES:\n";
    
    if (word_length > 0) {
        prompt += "- Le mot a " + std::to_string(word_length) + " lettres\n";
    }
    
    if (!first_letter.empty()) {
        prompt += "- Le mot commence par la lettre '" + first_letter + "'\n";
    }
    
    if (is_concrete) {
        prompt += "- Le mot désigne quelque chose de concret\n";
    }
    
    if (is_animal) {
        prompt += "- Le mot désigne un animal\n";
    }
    
    if (is_object) {
        prompt += "- Le mot désigne un objet\n";
    }
    
    if (is_edible) {
        prompt += "- Le mot désigne quelque chose de comestible\n";
    }
    
    if (!confirmed_letters.empty()) {
        prompt += "- Lettres confirmées: ";
        for (char c : confirmed_letters) {
            prompt += c;
            prompt += ", ";
        }
        prompt.pop_back(); prompt.pop_back();
            prompt += "\n";
        }
        
    if (!rejected_letters.empty()) {
        prompt += "- Lettres absentes: ";
        for (char c : rejected_letters) {
            prompt += c;
            prompt += ", ";
        }
        prompt.pop_back(); prompt.pop_back();
            prompt += "\n";
        }
        
    if (!rejected_words.empty()) {
        prompt += "- Mots déjà proposés et rejetés (NE PAS REPROPOSER): ";
        for (const auto& word : rejected_words) {
            prompt += word + ", ";
        }
        prompt.pop_back(); prompt.pop_back();
            prompt += "\n";
        }
        
    // Déterminer la stratégie en fonction du nombre de questions posées
    int question_count = history.size();
    bool should_propose = false;
    
    if (question_count < 3) {
        // Phase 1: Questions générales sur la nature du mot
        prompt += "\nSTRATÉGIE: Tu es en phase initiale. Pose une question sur la nature générale du mot (objet, animal, etc.).\n";
        should_propose = false;
    } else if (question_count < 6) {
        // Phase 2: Questions sur les caractéristiques spécifiques
        prompt += "\nSTRATÉGIE: Tu es en phase de caractérisation. Pose une question sur des caractéristiques spécifiques ou des lettres.\n";
        should_propose = (confirmed_letters.size() >= 3 && !first_letter.empty() && proposal_count < 1);
    } else if (question_count < 10) {
        // Phase 3: Questions sur les lettres
        prompt += "\nSTRATÉGIE: Tu es en phase d'identification des lettres. Continue à poser des questions sur les lettres.\n";
        should_propose = (confirmed_letters.size() >= 2 && question_count % 3 == 0 && proposal_count < 2);
    } else {
        // Phase 4: Propositions de mots
        prompt += "\nSTRATÉGIE: Tu es en phase finale. Tu peux alterner entre questions sur les lettres et propositions de mots.\n";
        should_propose = (question_count % 2 == 0);
    }
    
    // Si trop de propositions ont déjà été faites, forcer des questions
    if (proposal_count >= question_count / 3) {
        should_propose = false;
        prompt += "\nATTENTION: Tu as déjà fait beaucoup de propositions. Concentre-toi sur des questions pour obtenir plus d'informations.\n";
    }
    
    // Si des mots ont déjà été rejetés, rappeler explicitement de ne pas les reproposer
    if (!rejected_words.empty()) {
        prompt += "\nATTENTION: Ne propose JAMAIS les mots suivants qui ont déjà été rejetés: ";
        for (const auto& word : rejected_words) {
            prompt += word + ", ";
        }
        prompt.pop_back(); prompt.pop_back();
        prompt += ".\n";
    }
    
    // Instruction finale
    if (should_propose) {
        prompt += "\nPropose UN SEUL MOT qui correspond aux indices, en utilisant exactement le format: 'Je pense que c'est [mot]'.\n";
        prompt += "IMPORTANT: Vérifie que ton mot n'a pas déjà été proposé et rejeté auparavant.\n";
    } else {
        prompt += "\nPose une question fermée (oui/non) pertinente pour obtenir plus d'informations sur le mot.\n";
        prompt += "IMPORTANT: Évite de poser des questions déjà posées précédemment.\n";
    }
    
    prompt += "Réponds avec UNE SEULE phrase, soit une question directe, soit une proposition de mot.";
    
    // Envoyer la requête à l'IA
    std::string response = sendRequest(prompt);
    
    // Nettoyer la réponse
    std::vector<std::string> prefixes = {
        "Question: ", "Ma question: ", "Je pose la question: ",
        "Je demande: ", "Pour continuer: ", "Prochaine question: ",
        "Voici ma question: ", "Ma prochaine question: "
    };
    
    for (const auto& prefix : prefixes) {
        if (response.substr(0, prefix.length()) == prefix) {
            response = response.substr(prefix.length());
            break;
        }
    }
    
    // Vérifier si la réponse est une proposition qui a déjà été rejetée
    std::string normalized_response = normalizeWord(response);
    bool is_repeated_proposal = false;
    
    for (const auto& word : rejected_words) {
        std::string normalized_word = normalizeWord(word);
        if (normalized_response.find("je pense que c'est " + normalized_word) != std::string::npos ||
            normalized_response.find("est-ce que c'est " + normalized_word) != std::string::npos ||
            normalized_response.find("est ce que c'est " + normalized_word) != std::string::npos ||
            normalized_response.find("s'agit-il de " + normalized_word) != std::string::npos ||
            normalized_response.find("s'agit-il du mot " + normalized_word) != std::string::npos) {
            
            is_repeated_proposal = true;
            break;
        }
    }
    
    // Si c'est une proposition répétée, générer une question sur une lettre non vérifiée
    if (is_repeated_proposal) {
        // Générer une question sur une lettre non encore vérifiée
        for (char c = 'a'; c <= 'z'; c++) {
            if (confirmed_letters.find(c) == confirmed_letters.end() && 
                rejected_letters.find(c) == rejected_letters.end()) {
                response = "Est-ce que le mot contient la lettre '" + std::string(1, c) + "' ?";
                break;
            }
        }
    }
    
    // Ajouter la question à l'historique
    history.push_back(response);
    
    return response;
}

std::string Chatbot::sendRequest(const std::string& prompt) {
    if (!isConnected()) {
        return generateOfflineResponse(prompt);
    }
    
    try {
        // Construire le payload JSON
        nlohmann::json payload = buildPayload(prompt);
        
        // Effectuer la requête API
        cpr::Response r = makeApiRequest(payload);
        
        // Traiter la réponse
        if (r.status_code == 200) {
            return handleSuccessfulResponse(r);
        } else {
            last_error = handleErrorResponse(r);
            return generateOfflineResponse(prompt);
        }
    } catch (const std::exception& e) {
        last_error = std::string("Erreur lors de la requête API: ") + e.what();
        return generateOfflineResponse(prompt);
    }
}

std::string Chatbot::cleanResponseText(const std::string& response, const std::vector<std::string>& prefixes) {
    std::string clean_response = response;
    
    // Supprimer les préfixes courants
    for (const auto& prefix : prefixes) {
        if (clean_response.substr(0, prefix.length()) == prefix) {
            clean_response = clean_response.substr(prefix.length());
            break;
        }
    }
    
    // Supprimer les espaces au début et à la fin
    while (!clean_response.empty() && std::isspace(clean_response.front())) {
        clean_response.erase(0, 1);
    }
    while (!clean_response.empty() && std::isspace(clean_response.back())) {
        clean_response.pop_back();
    }
    
    return clean_response;
}

std::string Chatbot::handleVictory() {
    gameEnded = true;
    games_won++;
    total_games++;
    score += 10;
    
    return "🎉 Bravo ! J'ai deviné votre mot ! Merci d'avoir joué avec moi.";
}

void Chatbot::initializeWordKnowledge() {
    // Cette fonction initialise les connaissances factuelles sur le mot choisi
    // pour aider l'IA à répondre de manière cohérente aux questions
    
    // Vider les connaissances précédentes
    factual_knowledge.clear();
    synonyms.clear();
    
    // Si le mot n'est pas défini, ne rien faire
    if (chosen_word.empty()) {
        return;
    }
    
    // Normaliser le mot pour la recherche
    std::string normalized_word = normalizeWord(chosen_word);
    
    // Définir les attributs généraux en fonction de la catégorie
    if (chosen_category == "Fruits") {
        factual_knowledge[normalized_word]["comestible"] = true;
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["organique"] = true;
        factual_knowledge[normalized_word]["naturel"] = true;
        factual_knowledge[normalized_word]["végétal"] = true;
        factual_knowledge[normalized_word]["aliment"] = true;
        factual_knowledge[normalized_word]["fruit"] = true;
        synonyms[normalized_word] = {"fruit", "aliment", "nourriture"};
    } 
    else if (chosen_category == "Légumes") {
        factual_knowledge[normalized_word]["comestible"] = true;
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["organique"] = true;
        factual_knowledge[normalized_word]["naturel"] = true;
        factual_knowledge[normalized_word]["végétal"] = true;
        factual_knowledge[normalized_word]["aliment"] = true;
        factual_knowledge[normalized_word]["légume"] = true;
        synonyms[normalized_word] = {"légume", "aliment", "nourriture", "végétal"};
    }
    else if (chosen_category == "Animaux") {
        factual_knowledge[normalized_word]["vivant"] = true;
        factual_knowledge[normalized_word]["organique"] = true;
        factual_knowledge[normalized_word]["naturel"] = true;
        factual_knowledge[normalized_word]["animal"] = true;
        factual_knowledge[normalized_word]["être vivant"] = true;
        synonyms[normalized_word] = {"animal", "bête", "créature"};
    }
    else if (chosen_category == "Objets") {
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["organique"] = false;
        factual_knowledge[normalized_word]["objet"] = true;
        factual_knowledge[normalized_word]["chose"] = true;
        synonyms[normalized_word] = {"objet", "chose", "article"};
    }
    else if (chosen_category == "Villes") {
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["lieu"] = true;
        factual_knowledge[normalized_word]["endroit"] = true;
        factual_knowledge[normalized_word]["ville"] = true;
        factual_knowledge[normalized_word]["habité"] = true;
        synonyms[normalized_word] = {"ville", "cité", "agglomération", "commune"};
    }
    else if (chosen_category == "Pays") {
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["lieu"] = true;
        factual_knowledge[normalized_word]["endroit"] = true;
        factual_knowledge[normalized_word]["pays"] = true;
        factual_knowledge[normalized_word]["nation"] = true;
        factual_knowledge[normalized_word]["état"] = true;
        factual_knowledge[normalized_word]["habité"] = true;
        synonyms[normalized_word] = {"pays", "nation", "état", "contrée"};
    }
    else if (chosen_category == "Sports") {
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["activité"] = true;
        factual_knowledge[normalized_word]["sport"] = true;
        factual_knowledge[normalized_word]["loisir"] = true;
        synonyms[normalized_word] = {"sport", "activité physique", "discipline"};
    }
    else if (chosen_category == "Métiers") {
        factual_knowledge[normalized_word]["vivant"] = false;
        factual_knowledge[normalized_word]["activité"] = true;
        factual_knowledge[normalized_word]["profession"] = true;
        factual_knowledge[normalized_word]["métier"] = true;
        factual_knowledge[normalized_word]["travail"] = true;
        synonyms[normalized_word] = {"métier", "profession", "travail", "occupation"};
    }
}

std::string Chatbot::generateOfflineResponse(const std::string& prompt) {
    // Cette fonction génère une réponse simple en mode hors ligne
    // basée sur des règles prédéfinies et le contenu du prompt
    
    // Normaliser le prompt pour la recherche
    std::string normalized_prompt = normalizeWord(prompt);
    
    // Détecter si c'est une question oui/non
    bool is_yes_no_question = (normalized_prompt.find("est-ce") != std::string::npos ||
                              normalized_prompt.find("est ce") != std::string::npos ||
                              normalized_prompt.find("a-t-il") != std::string::npos ||
                              normalized_prompt.find("a t il") != std::string::npos ||
                              normalized_prompt.find("peut-on") != std::string::npos ||
                              normalized_prompt.find("peut on") != std::string::npos);
    
    // Si c'est pour le mode de devinette où l'IA doit deviner
    if (normalized_prompt.find("jeu de devinettes") != std::string::npos && 
        normalized_prompt.find("deviner un mot") != std::string::npos) {
        
        // Liste de questions génériques pour deviner un mot
        static const std::vector<std::string> generic_questions = {
            "Est-ce que c'est un être vivant ?",
            "Est-ce que c'est un objet ?",
            "Est-ce que c'est comestible ?",
            "Est-ce que c'est utilisé quotidiennement ?",
            "Est-ce que c'est plus grand qu'une boîte à chaussures ?",
            "Est-ce que c'est de couleur verte ?",
            "Est-ce que ça se trouve dans une maison ?",
            "Est-ce que c'est un animal ?",
            "Est-ce que c'est un fruit ou un légume ?",
            "Je pense que c'est un chat, est-ce correct ?",
            "Est-ce que c'est un chien ?",
            "Est-ce que c'est une table ?",
            "Est-ce que c'est une pomme ?",
            "Est-ce que c'est un ordinateur ?"
        };
        
        // Choisir une question aléatoire
        std::uniform_int_distribution<> dist(0, generic_questions.size() - 1);
        return generic_questions[dist(rng)];
    }
    
    // Si c'est une question sur le mot à deviner (mode où le joueur devine)
    if (!chosen_word.empty() && is_yes_no_question) {
        std::string normalized_word = normalizeWord(chosen_word);
        
        // Vérifier si la question mentionne directement le mot
        if (normalized_prompt.find(normalized_word) != std::string::npos) {
            return "Oui";
        }
        
        // Vérifier les attributs connus du mot
        for (const auto& attr_pair : factual_knowledge[normalized_word]) {
            if (normalized_prompt.find(attr_pair.first) != std::string::npos) {
                return attr_pair.second ? "Oui" : "Non";
            }
        }
        
        // Si on ne trouve pas d'attribut spécifique, retourner une réponse aléatoire
        std::uniform_int_distribution<> dist(0, 1);
        return dist(rng) == 0 ? "Oui" : "Non";
    }
    
    // Réponse par défaut
    return "Je ne suis pas sûr. Pouvez-vous reformuler votre question ?";
}

nlohmann::json Chatbot::buildPayload(const std::string& prompt) {
    nlohmann::json payload = {
        {"model", model},
        {"messages", nlohmann::json::array({
            {{"role", "user"}, {"content", prompt}}
        })},
        {"temperature", 0.7},
        {"max_tokens", 150}
    };
    
    // Ajouter des options spécifiques pour certains modèles
    if (isLlamaModel()) {
        addLlamaSpecificOptions(payload);
    }
    
    return payload;
}

bool Chatbot::isLlamaModel() {
    return model.find("llama") != std::string::npos || 
           model.find("Llama") != std::string::npos;
}

void Chatbot::addLlamaSpecificOptions(nlohmann::json& payload) {
    // Options spécifiques pour les modèles Llama
    payload["stop"] = nlohmann::json::array({"<|im_end|>"});
    payload["stream"] = false;
}

cpr::Response Chatbot::makeApiRequest(const nlohmann::json& payload) {
    // Préparer les en-têtes
    cpr::Header headers = {
        {"Content-Type", "application/json"},
        {"Authorization", "Bearer " + api_key}
    };
    
    // Effectuer la requête POST
    return cpr::Post(
        cpr::Url{server_url},
        cpr::Body{payload.dump()},
        headers,
        cpr::Timeout{30000}  // 30 secondes de timeout
    );
}

std::string Chatbot::handleSuccessfulResponse(const cpr::Response& r) {
    try {
        nlohmann::json response = nlohmann::json::parse(r.text);
        return extractContent(response);
    } catch (const std::exception& e) {
        if (debug_mode) {
            std::cerr << "Erreur lors du parsing de la réponse: " << e.what() << std::endl;
        }
        return "Désolé, je n'ai pas pu comprendre la réponse.";
    }
}

std::string Chatbot::extractContent(const nlohmann::json& response) {
    // Extraire le contenu selon le format de réponse
    try {
        // Format standard OpenAI
        if (response.contains("choices") && 
            !response["choices"].empty() && 
            response["choices"][0].contains("message") && 
            response["choices"][0]["message"].contains("content")) {
            return response["choices"][0]["message"]["content"];
        }
        
        // Format alternatif (certains modèles)
        if (response.contains("choices") && 
            !response["choices"].empty() && 
            response["choices"][0].contains("text")) {
            return response["choices"][0]["text"];
        }
        
        // Format Llama
        if (response.contains("generation") && 
            response["generation"].is_string()) {
            return response["generation"];
        }
        
        // Si aucun format connu n'est trouvé, retourner la réponse brute
        return response.dump();
    } catch (const std::exception& e) {
        if (debug_mode) {
            std::cerr << "Erreur lors de l'extraction du contenu: " << e.what() << std::endl;
        }
        return "Désolé, je n'ai pas pu extraire le contenu de la réponse.";
    }
}

std::string Chatbot::handleErrorResponse(const cpr::Response& r) {
    std::string error_message = "Erreur " + std::to_string(r.status_code) + ": ";
    
    try {
        nlohmann::json error = nlohmann::json::parse(r.text);
        if (error.contains("error") && error["error"].contains("message")) {
            error_message += error["error"]["message"].get<std::string>();
        } else {
            error_message += "Réponse inattendue du serveur.";
        }
    } catch (...) {
        error_message += "Impossible de parser la réponse d'erreur.";
    }
    
    return error_message;
}

bool Chatbot::isConnected() {
    if (!connection_tested) {
        is_connected = testConnection();
        connection_tested = true;
    }
    return is_connected;
}

bool Chatbot::testConnection() {
    try {
        // Préparer une requête simple pour tester la connexion
        nlohmann::json test_payload = {
            {"model", model},
            {"messages", nlohmann::json::array({
                {{"role", "user"}, {"content", "Bonjour"}}
            })},
            {"max_tokens", 5}
        };
        
        // Préparer les en-têtes
        cpr::Header headers = {
            {"Content-Type", "application/json"},
            {"Authorization", "Bearer " + api_key}
        };
        
        // Effectuer une requête avec un timeout court
        cpr::Response r = cpr::Post(
            cpr::Url{server_url},
            cpr::Body{test_payload.dump()},
            headers,
            cpr::Timeout{5000}  // 5 secondes de timeout
        );
        
        // Vérifier si la requête a réussi
        return r.status_code == 200;
    } catch (...) {
        return false;
    }
}

void Chatbot::checkConnectionStatus() {
    is_connected = testConnection();
    connection_tested = true;
}

void Chatbot::setUserThinking() {
    // Cette fonction initialise le mode où l'IA devine le mot du joueur
    reset();
    gameEnded = false;
    first_display = true;
    is_thinking = true;
    
    // Initialiser le contexte pour ce mode de jeu avec des instructions claires et précises
    context = "Tu es une IA jouant à un jeu de devinettes où tu dois deviner un mot auquel l'utilisateur pense. "
              "Tu dois être méthodique, logique et efficace pour trouver le mot le plus rapidement possible. "
              "Voici comment procéder:\n\n"
              "1. Pose d'abord des questions générales sur la nature du mot (objet, animal, etc.)\n"
              "2. Affine progressivement tes questions en fonction des réponses précédentes\n"
              "3. Pose uniquement des questions fermées auxquelles on peut répondre par OUI ou NON\n"
              "4. Ne pose jamais de questions qui contredisent les informations déjà obtenues\n"
              "5. Une fois que tu as suffisamment d'informations, propose un mot avec la formulation 'Je pense que c'est [mot]'\n"
              "6. Sois cohérent dans ta logique de questionnement et évite les questions redondantes\n"
              "7. N'oublie pas que l'utilisateur pense à un seul mot précis, pas à un concept général";
}

void Chatbot::displayFinalStats() const {
    std::cout << "\n📊 Statistiques finales:\n";
    std::cout << "   Parties jouées: " << total_games << "\n";
    std::cout << "   Parties gagnées: " << games_won << "\n";
    std::cout << "   Taux de réussite: " << (total_games > 0 ? (games_won * 100 / total_games) : 0) << "%\n";
    std::cout << "   Score total: " << score << " point(s)\n\n";
}

std::string Chatbot::normalizeWord(const std::string& word) const {
    std::string normalized;
    for (char c : word) {
        if (std::isalpha(c)) {
            normalized += std::tolower(c);
        }
    }
    return normalized;
}

std::string Chatbot::cleanResponseForDisplay(const std::string& response) {
    // Nettoyer la réponse pour l'affichage
    std::string cleaned_response = response;
    
    // Supprimer les espaces au début et à la fin
    cleaned_response.erase(0, cleaned_response.find_first_not_of(" \t\n\r"));
    cleaned_response.erase(cleaned_response.find_last_not_of(" \t\n\r") + 1);
    
    // Convertir en minuscules pour la comparaison
    std::string lowercase_response = cleaned_response;
    std::transform(lowercase_response.begin(), lowercase_response.end(), lowercase_response.begin(),
                  [](unsigned char c){ return std::tolower(c); });
    
    // Vérifier si la réponse est clairement "oui" ou "non"
    if (lowercase_response == "oui" || lowercase_response == "yes" || 
        lowercase_response == "ouais" || lowercase_response == "bien sûr" || 
        lowercase_response == "bien sur" || lowercase_response == "affirmatif" ||
        lowercase_response == "tout à fait" || lowercase_response == "tout a fait" ||
        lowercase_response == "absolument" || lowercase_response == "exact" ||
        lowercase_response == "exactement" || lowercase_response == "correct" ||
        lowercase_response == "d'accord" || lowercase_response == "daccord" ||
        lowercase_response == "ok" || lowercase_response == "okay") {
        return "Oui";
    } 
    else if (lowercase_response == "non" || lowercase_response == "no" || 
             lowercase_response == "pas du tout" || lowercase_response == "négatif" || 
             lowercase_response == "negatif" || lowercase_response == "aucunement" ||
             lowercase_response == "nullement" || lowercase_response == "absolument pas" ||
             lowercase_response == "certainement pas" || lowercase_response == "incorrect" ||
             lowercase_response == "faux" || lowercase_response == "inexact") {
        return "Non";
    }
    
    // Si la réponse n'est pas clairement "oui" ou "non", utiliser extractYesNoResponse
    std::string extracted = extractYesNoResponse(cleaned_response);
    if (extracted == "oui") {
        return "Oui";
    } 
    else if (extracted == "non") {
        return "Non";
    }
    
    // Si la réponse n'est toujours pas claire, retourner la réponse nettoyée
    // Limiter la longueur de la réponse
    if (cleaned_response.length() > 100) {
        cleaned_response = cleaned_response.substr(0, 97) + "...";
    }
    
    // Supprimer les sauts de ligne en trop et les espaces multiples
    std::string final_result;
    bool last_was_space = false;
    
    for (char c : cleaned_response) {
        if (c == '\n' || c == '\r' || c == '\t') {
            if (!last_was_space) {
                final_result += ' ';
                last_was_space = true;
            }
        } else if (c == ' ') {
            if (!last_was_space) {
                final_result += c;
                last_was_space = true;
            }
        } else {
            final_result += c;
            last_was_space = false;
        }
    }
    
    // Supprimer les espaces au début et à la fin
    final_result.erase(0, final_result.find_first_not_of(" "));
    final_result.erase(final_result.find_last_not_of(" ") + 1);
    
    // Mettre la première lettre en majuscule
    if (!final_result.empty()) {
        final_result[0] = std::toupper(final_result[0]);
    }
    
    return final_result;
}

std::string Chatbot::extractYesNoResponse(const std::string& response) {
    // Normaliser la réponse pour faciliter la recherche
    std::string normalized = normalizeWord(response);
    
    // Patterns d'affirmation
    std::vector<std::string> affirmation_patterns = {
        "oui", "affirmatif", "exact", "correct", "vrai", "juste", "positif", "bien sur",
        "certainement", "absolument", "tout a fait", "effectivement", "en effet",
        "cest ca", "cest exact", "cest vrai", "cest juste", "cest bien", "cest correct",
        "je confirme", "je suis daccord", "je valide"
    };
    
    // Patterns de négation
    std::vector<std::string> negation_patterns = {
        "non", "negatif", "incorrect", "faux", "inexact", "pas", "jamais", "aucun",
        "aucunement", "nullement", "absolument pas", "certainement pas", "pas du tout",
        "ce nest pas", "ce nest pas ca", "ce nest pas vrai", "ce nest pas exact",
        "je ne confirme pas", "je ne suis pas daccord", "je ne valide pas"
    };
    
    // Vérifier les patterns d'affirmation
    for (const auto& pattern : affirmation_patterns) {
        if (normalized.find(pattern) != std::string::npos) {
            // Vérifier qu'il n'y a pas de négation juste avant
            size_t pos = normalized.find(pattern);
            if (pos > 0) {
                std::string before = normalized.substr(std::max(0, static_cast<int>(pos) - 10), 10);
                if (before.find("ne ") != std::string::npos || 
                    before.find("n'") != std::string::npos || 
                    before.find("pas ") != std::string::npos) {
                    continue; // Négation détectée, ignorer ce pattern
                }
            }
            return "oui";
        }
    }
    
    // Vérifier les patterns de négation
    for (const auto& pattern : negation_patterns) {
        if (normalized.find(pattern) != std::string::npos) {
            return "non";
        }
    }
    
    // Si la réponse contient explicitement "oui" ou "non"
    if (normalized.find("oui") != std::string::npos) {
        return "oui";
    }
    if (normalized.find("non") != std::string::npos) {
        return "non";
    }
    
    // Analyse plus fine pour les cas ambigus
    // Compter le nombre de mots positifs et négatifs
    int positive_count = 0;
    int negative_count = 0;
    
    std::vector<std::string> positive_words = {
        "vrai", "correct", "exact", "juste", "bien", "positif", "accord", "confirme"
    };
    
    std::vector<std::string> negative_words = {
        "faux", "incorrect", "inexact", "erreur", "negatif", "desaccord", "infirme"
    };
    
    for (const auto& word : positive_words) {
        if (normalized.find(word) != std::string::npos) {
            positive_count++;
        }
    }
    
    for (const auto& word : negative_words) {
        if (normalized.find(word) != std::string::npos) {
            negative_count++;
        }
    }
    
    // Si plus de mots positifs que négatifs
    if (positive_count > negative_count) {
        return "oui";
    }
    
    // Si plus de mots négatifs que positifs
    if (negative_count > positive_count) {
        return "non";
    }
    
    // Si aucun indice clair n'est trouvé
    return "";
}

std::string Chatbot::forceYesNoResponse(const std::string& question) {
    // Construire un prompt clair pour forcer une réponse oui/non
    std::string prompt = "Pour la question suivante, réponds UNIQUEMENT par 'oui' ou 'non', sans aucune explication.\n\n";
    prompt += "Question: " + question + "\n\n";
    prompt += "IMPORTANT: Ta réponse doit être UNIQUEMENT le mot 'oui' ou le mot 'non' en minuscules, sans aucun autre texte.";
    
    // Envoyer la requête à l'IA
    std::string response = sendRequest(prompt);
    
    // Nettoyer la réponse
    std::string cleaned_response = response;
    cleaned_response.erase(0, cleaned_response.find_first_not_of(" \t\n\r"));
    cleaned_response.erase(cleaned_response.find_last_not_of(" \t\n\r") + 1);
    
    // Convertir en minuscules
    std::transform(cleaned_response.begin(), cleaned_response.end(), cleaned_response.begin(),
                  [](unsigned char c){ return std::tolower(c); });
    
    // Vérifier si la réponse est clairement "oui" ou "non"
    if (cleaned_response == "oui" || cleaned_response == "non") {
        return cleaned_response;
    }
    
    // Si la réponse n'est pas clairement "oui" ou "non", utiliser extractYesNoResponse
    std::string extracted = extractYesNoResponse(cleaned_response);
    if (!extracted.empty()) {
        return extracted;
    }
    
    // Si toujours pas de réponse claire, faire une seconde tentative
    prompt = "IMPORTANT: Réponds UNIQUEMENT par le mot 'oui' ou le mot 'non' à cette question:\n\n";
    prompt += question + "\n\n";
    prompt += "Ta réponse doit être UNIQUEMENT 'oui' ou 'non', rien d'autre.";
    
    std::string second_response = sendRequest(prompt);
    cleaned_response = second_response;
    cleaned_response.erase(0, cleaned_response.find_first_not_of(" \t\n\r"));
    cleaned_response.erase(cleaned_response.find_last_not_of(" \t\n\r") + 1);
    
    // Convertir en minuscules
    std::transform(cleaned_response.begin(), cleaned_response.end(), cleaned_response.begin(),
                  [](unsigned char c){ return std::tolower(c); });
    
    // Vérifier à nouveau si la réponse est clairement "oui" ou "non"
    if (cleaned_response == "oui" || cleaned_response == "non") {
        return cleaned_response;
    }
    
    // Utiliser à nouveau extractYesNoResponse
    extracted = extractYesNoResponse(cleaned_response);
    if (!extracted.empty()) {
        return extracted;
    }
    
    // En dernier recours, analyser la première lettre
    if (!cleaned_response.empty()) {
        char first_letter = std::tolower(cleaned_response[0]);
        if (first_letter == 'o') {
            return "oui";
        } else if (first_letter == 'n') {
            return "non";
        }
    }
    
    // Si tout échoue, retourner une réponse par défaut
    return "non";
}
