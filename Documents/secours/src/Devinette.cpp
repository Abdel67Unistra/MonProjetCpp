#include "Devinette.hpp"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <thread>
#include <chrono>
#include <iomanip>
#include <set>
#include <random>
#include <regex>

void pause(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

Devinette::Devinette(const std::string& api_key, const std::string& model_name,
                     const std::string& server_url)
    : game_state(GameState::INIT),
      difficulty_level(1),
      score_player(0),
      score_ai(0),
      max_attempts_player(16),
      max_attempts_ai(10),
      debug_mode(false),
      chatbot(api_key, model_name.empty() ? "gpt-3.5-turbo" : model_name, server_url, false) {
    std::cout << "Initialisation du jeu de devinettes..." << std::endl;
}

void Devinette::start() {
    clearScreen();
    displayWelcome();

    bool continue_playing = true;
    while (continue_playing) {
        switch (game_state) {
            case GameState::INIT:
                showMenu();
                break;
            case GameState::PLAYER_GUESSING:
                playerGuessingRound();
                break;
            case GameState::AI_GUESSING:
                aiGuessingRound();
                break;
            case GameState::GAME_OVER:
                continue_playing = askPlayAgain();
                break;
        }
    }

    displayGoodbye();
}

void Devinette::displayWelcome() {
    std::cout << "\n🎮 ================================================= 🎮" << std::endl;
    std::cout << "🎲       JEU DE DEVINETTES AVEC IA       🎲" << std::endl;
    std::cout << "🎮 ================================================= 🎮\n" << std::endl;

    std::cout << "🔹 Mode 1: Devinez le mot auquel l'IA pense" << std::endl;
    std::cout << "🔹 Mode 2: L'IA devine le mot auquel vous pensez\n" << std::endl;

    std::cout << "💡 Comment jouer:" << std::endl;
    std::cout << "   - Posez des questions qui se répondent par oui/non" << std::endl;
    std::cout << "   - Quand vous pensez avoir trouvé, proposez directement le mot" << std::endl;
    std::cout << "   - Tapez 'abandonner' à tout moment pour revenir au menu\n" << std::endl;

    std::cout << "📊 Difficulté actuelle: " << difficulty_level << " ("
              << (difficulty_level == 1 ? "Facile" : (difficulty_level == 2 ? "Normal" : "Difficile"))
              << ")" << std::endl;

    std::cout << "\nAppuyez sur Entrée pour continuer..." << std::endl;
    std::cin.get();
    clearScreen();
}

void Devinette::showMenu() {
    clearScreen();
    std::cout << "\n🎮 --- Menu Principal --- 🎮" << std::endl;
    std::cout << "1. Deviner le mot de l'IA" << std::endl;
    std::cout << "2. L'IA devine mon mot" << std::endl;
    std::cout << "3. Difficulté (actuelle: " << difficulty_level << " - "
              << (difficulty_level == 1 ? "Facile" : (difficulty_level == 2 ? "Normal" : "Difficile"))
              << ")" << std::endl;
    std::cout << "4. Score" << std::endl;
    std::cout << "5. Historique" << std::endl;
    std::cout << "6. Aide" << std::endl;
    std::cout << (debug_mode ? "7. Désactiver le mode débogage" : "7. Activer le mode débogage") << std::endl;
    std::cout << "8. Quitter" << std::endl;
    std::cout << "\nChoix: ";

    int choice = getIntInput(1, 8);

    switch (choice) {
        case 1:
            game_state = GameState::PLAYER_GUESSING;
            preparePlayerGuessingRound();
            break;
        case 2:
            game_state = GameState::AI_GUESSING;
            prepareAIGuessingRound();
            break;
        case 3:
            setDifficulty();
            break;
        case 4:
            displayScore();
            break;
        case 5:
            displayHistory();
            break;
        case 6:
            displayHelp();
            break;
        case 7:
            toggleDebugMode();
            break;
        case 8:
            game_state = GameState::GAME_OVER;
            break;
    }
}

void Devinette::preparePlayerGuessingRound() {
    clearScreen();
    std::cout << "\n🎲 --- Mode: Devinez le mot de l'IA --- 🎲" << std::endl;
    std::cout << "\n⏳ L'IA est en train de penser à un mot..." << std::endl;

    for (int i = 0; i < 3; i++) {
        std::cout << ".";
        std::cout.flush();
        pause(600);
    }
}

void Devinette::playerGuessingRound() {
    // Initialiser le jeu
    chatbot.thinkOfWord();
    
    std::string word = chatbot.getChosenWord();
    std::string category = chatbot.getChosenCategory();
    
    int attempts = 0;
    bool game_won = false;
    std::string question;
    std::vector<std::string> questions;
    std::vector<std::string> answers;
    
    while (attempts < max_attempts_player && !game_won) {
        // Afficher l'historique des questions et réponses
        clearScreen();
        std::cout << "\n🎲 --- Mode: Devinez le mot de l'IA --- 🎲" << std::endl;
        
        // Afficher le mot uniquement en mode débogage
        if (debug_mode) {
            std::cout << "\nMot à deviner: " << word << std::endl;
        }
        
        std::cout << "Questions restantes: " << (max_attempts_player - attempts) << "/" << max_attempts_player << std::endl;
        
        // Afficher l'historique
        if (!questions.empty()) {
            std::cout << "\nHistorique des questions:" << std::endl;
            for (size_t i = 0; i < questions.size(); ++i) {
                std::cout << "Q" << (i + 1) << ": " << questions[i] << std::endl;
                std::cout << "R" << (i + 1) << ": " << answers[i] << std::endl;
            }
        }
        
        // Demander une nouvelle question
        std::cout << "\nQuestion " << (attempts + 1) << "/" << max_attempts_player << ": ";
        std::getline(std::cin, question);
        
        // Vérifier si l'utilisateur veut abandonner
        if (question == "abandonner") {
            std::cout << "Partie abandonnée. Le mot était: " << word << std::endl;
            pause(2000);
            game_state = GameState::INIT;
            return;
        }
        
        // Traiter la question avec l'IA
        std::string response = chatbot.askQuestion(question);
        
        // Vérifier si la réponse indique une victoire
        if (response.find("VICTOIRE") != std::string::npos) {
            clearScreen();
            std::cout << "\n🎲 --- Mode: Devinez le mot de l'IA --- 🎲" << std::endl;
            
            // Afficher l'historique complet
            if (!questions.empty()) {
                std::cout << "\nHistorique des questions:" << std::endl;
                for (size_t i = 0; i < questions.size(); ++i) {
                    std::cout << "Q" << (i + 1) << ": " << questions[i] << std::endl;
                    std::cout << "R" << (i + 1) << ": " << answers[i] << std::endl;
                }
            }
            
            // Afficher la dernière question et la réponse de victoire
            std::cout << "\nQ" << (questions.size() + 1) << ": " << question << std::endl;
            std::cout << response << std::endl;
            
            score_player++;
            game_won = true;
            pause(2000);
        } else {
            // Ajouter la question et la réponse à l'historique
            questions.push_back(question);
            answers.push_back(response);
        }
        
        attempts++;
    }
    
    if (!game_won) {
        clearScreen();
        std::cout << "\n⏰ Temps écoulé ! Le mot était: " << word << std::endl;
        score_ai++;
    }
    
    std::cout << "\nAppuyez sur Entrée pour continuer...";
    std::cin.get();
    game_state = GameState::INIT;
}

void Devinette::prepareAIGuessingRound() {
    clearScreen();
    std::cout << "\n🎲 --- Mode: L'IA devine votre mot --- 🎲" << std::endl;
    std::cout << "\n💡 Instructions:" << std::endl;
    std::cout << "1. Pensez à un mot simple du quotidien (nom commun concret)" << std::endl;
    std::cout << "2. L'IA vous posera des questions auxquelles vous répondrez par 'oui' ou 'non'" << std::endl;
    std::cout << "3. Quand l'IA propose un mot, indiquez si c'est correct en répondant 'oui'" << std::endl;
    std::cout << "4. Tapez 'abandonner' à tout moment pour revenir au menu" << std::endl;

    if (difficulty_level == 1) {
        max_attempts_ai = 15;
        std::cout << "\nMode Facile: L'IA a " << max_attempts_ai << " questions à poser." << std::endl;
    } else if (difficulty_level == 2) {
        max_attempts_ai = 12;
        std::cout << "\nMode Normal: L'IA a " << max_attempts_ai << " questions à poser." << std::endl;
    } else {
        max_attempts_ai = 8;
        std::cout << "\nMode Difficile: L'IA n'a que " << max_attempts_ai << " questions à poser." << std::endl;
    }
}

void Devinette::aiGuessingRound() {
    // Initialiser le mode où l'IA devine le mot
    chatbot.setThinking();
    
    int attempts = 0;
    bool game_won = false;
    std::string user_answer;
    std::vector<std::string> ai_questions;
    std::vector<std::string> user_answers;
    std::set<std::string> proposed_words;  // Pour suivre les mots déjà proposés
    std::vector<std::string> rejected_words;  // Pour suivre les mots rejetés
    int proposal_count = 0;  // Compteur de propositions
    
    // Variables pour suivre les informations connues
    std::set<char> confirmed_letters;
    std::set<char> rejected_letters;
    std::string first_letter = "";
    int word_length = 0;
    bool is_concrete = false;
    std::map<std::string, bool> category_info;  // Pour suivre les informations de catégorie
    std::set<std::string> asked_questions;  // Pour éviter les questions répétées
    
    // Configuration initiale du contexte pour l'IA avec des instructions claires et précises
    std::string initial_prompt = "Tu es une IA jouant à un jeu de devinettes où tu dois deviner un mot auquel l'utilisateur pense. "
                               "Voici les règles STRICTES à suivre:\n\n"
                               "1. Tu dois poser des questions auxquelles on peut répondre par OUI ou NON uniquement\n"
                               "2. Formule TOUJOURS tes questions sous la forme: 'Est-ce que [question simple]?'\n"
                               "3. Ne fais JAMAIS référence à d'autres mots que celui que l'utilisateur pense\n"
                               "4. N'utilise JAMAIS de guillemets ou de citations dans tes questions\n"
                               "5. Ne demande JAMAIS si le mot est un certain mot spécifique sauf pour proposer une réponse finale\n"
                               "6. NE PROPOSE JAMAIS un mot qui a déjà été rejeté précédemment\n"
                               "7. Si tu proposes un mot et que la réponse est 'non', ce mot est définitivement éliminé\n"
                               "8. Ne pose JAMAIS deux fois la même question\n\n"
                               "EXEMPLES DE BONNES QUESTIONS:\n"
                               "- Est-ce que c'est un objet concret?\n"
                               "- Est-ce que c'est un animal?\n"
                               "- Est-ce que le mot commence par la lettre 'p'?\n"
                               "- Est-ce que le mot contient la lettre 'e'?\n\n"
                               "EXEMPLES DE MAUVAISES QUESTIONS (À ÉVITER ABSOLUMENT):\n"
                               "- Est-ce que le mot 'chat' est un animal? (Ne jamais référencer d'autres mots)\n"
                               "- Est-ce que \"table\" est un meuble? (Ne jamais utiliser de guillemets)\n"
                               "- Le mot 'maison' a-t-il 6 lettres? (Ne jamais référencer d'autres mots)\n\n"
                               "Commence par poser une question générale sur la nature du mot.";
    
    // Demander la première question à l'IA
    std::string ai_question = chatbot.sendRequest(initial_prompt);
    ai_question = formatQuestion(ai_question);
    
    // Ajouter la première question à l'ensemble des questions posées
    asked_questions.insert(normalizeWord(ai_question));
    
    std::cout << "\nPensez à un mot et l'IA va essayer de le deviner." << std::endl;
    std::cout << "Répondez par 'oui', 'non', 'trouve' ou 'abandonner'." << std::endl;
    pause(1000);
    
    while (attempts < max_attempts_ai && !game_won) {
        // Afficher l'historique des questions et réponses
        clearScreen();
        std::cout << "\n🎲 --- Mode: L'IA devine votre mot --- 🎲" << std::endl;
        std::cout << "\nQuestions restantes: " << (max_attempts_ai - attempts) << "/" << max_attempts_ai << std::endl;
        
        // Afficher l'historique
        if (!ai_questions.empty()) {
            std::cout << "\nHistorique des échanges:" << std::endl;
            for (size_t i = 0; i < ai_questions.size(); ++i) {
                std::cout << "IA " << (i + 1) << ": " << ai_questions[i] << std::endl;
                std::cout << "Vous " << (i + 1) << ": " << user_answers[i] << std::endl;
            }
        }
        
        // Vérifier si l'IA propose un mot déjà proposé ou rejeté
        bool is_repeated_proposal = false;
        std::string proposed_word = "";
        
        // Vérifier si c'est une proposition et extraire le mot proposé
        bool is_guess = false;
        bool is_multi_guess = false;
        std::vector<std::string> proposed_words_list;
        
        // Détecter les propositions multiples (format spécial pour la dernière question)
        if (attempts == max_attempts_ai - 1) {
            std::string q_lower = normalizeWord(ai_question);
            
            // Vérifier plusieurs variantes possibles de la formulation pour les propositions multiples
            bool found_multi_pattern = false;
            std::vector<std::string> multi_guess_patterns = {
                "je pense que c'est l'un de ces mots",
                "je pense que c'est lun de ces mots",
                "je pense que cest lun de ces mots",
                "je pense que c est l un de ces mots",
                "voici plusieurs propositions",
                "mes propositions sont",
                "je propose les mots suivants"
            };

            for (const auto& pattern : multi_guess_patterns) {
                if (q_lower.find(pattern) != std::string::npos) {
                    found_multi_pattern = true;
                    break;
                }
            }
            
            if (found_multi_pattern) {
                is_multi_guess = true;
                is_guess = true;
                
                // Extraire les mots proposés avec plusieurs méthodes
                std::vector<std::string> extracted_words;
                
                // Méthode 1: Pattern numéroté standard
                std::regex word_pattern("\\d\\)\\s*([^,\\d\\)]+)");
                std::smatch matches;
                std::string::const_iterator search_start(ai_question.cbegin());
                
                while (std::regex_search(search_start, ai_question.cend(), matches, word_pattern)) {
                    std::string word = matches[1];
                    // Nettoyer le mot
                    word.erase(0, word.find_first_not_of(" \t\n\r"));
                    word.erase(word.find_last_not_of(" \t\n\r") + 1);
                    
                    extracted_words.push_back(word);
                    search_start = matches.suffix().first;
                }
                
                // Méthode 2: Si aucun mot n'a été trouvé, rechercher après les deux-points
                if (extracted_words.empty()) {
                    size_t pos = q_lower.find(":");
                    if (pos != std::string::npos && pos + 1 < q_lower.length()) {
                        std::string words_part = ai_question.substr(pos + 1);
                        
                        // Diviser par virgules
                        std::vector<std::string> parts;
                        std::string delimiter = ",";
                        size_t last = 0;
                        size_t next = 0;
                        while ((next = words_part.find(delimiter, last)) != std::string::npos) {
                            parts.push_back(words_part.substr(last, next - last));
                            last = next + 1;
                        }
                        parts.push_back(words_part.substr(last));
                        
                        // Nettoyer chaque partie et extraire les mots
                        for (const auto& part : parts) {
                            std::regex word_regex("([a-zA-Zéèêëàâäîïôöùûüçñ]+)");
                            std::smatch word_matches;
                            std::string::const_iterator part_start(part.cbegin());
                            
                            while (std::regex_search(part_start, part.cend(), word_matches, word_regex)) {
                                std::string word = word_matches[1];
                                
                                // Nettoyer le mot
                                word.erase(0, word.find_first_not_of(" \t\n\r"));
                                word.erase(word.find_last_not_of(" \t\n\r") + 1);
                                
                                // Ne pas ajouter les mots trop courts ou les mots comme "et", "de", "des", etc.
                                std::vector<std::string> skip_words = {"et", "de", "des", "les", "ces", "un", "une", "le", "la"};
                                bool skip = false;
                                for (const auto& skip_word : skip_words) {
                                    if (word == skip_word) {
                                        skip = true;
                break;
            }
        }
        
                                if (!skip && word.length() >= 3) {
                                    extracted_words.push_back(word);
                                }
                                
                                part_start = word_matches.suffix().first;
                            }
                        }
                    }
                }
                
                // Méthode 3: Rechercher simplement des mots substantifs dans toute la question
                if (extracted_words.empty()) {
                    std::vector<std::string> common_nouns = {
                        "chat", "chien", "animal", "oiseau", "poisson", "table", "chaise", "lit", "armoire",
                        "voiture", "vélo", "train", "avion", "bateau", "maison", "appartement", "jardin",
                        "livre", "cahier", "stylo", "crayon", "ordinateur", "téléphone", "télévision",
                        "fruit", "légume", "pomme", "orange", "banane", "carotte", "tomate", "patate"
                    };
                    
                    for (const auto& noun : common_nouns) {
                        if (q_lower.find(noun) != std::string::npos) {
                            extracted_words.push_back(noun);
                        }
                    }
                }
                
                // Utiliser les mots extraits
                if (!extracted_words.empty()) {
                    proposed_words_list = extracted_words;
                    proposed_word = proposed_words_list[0]; // Prendre le premier mot comme proposition principale
                    
                    // Reformater la question pour qu'elle soit claire
                    ai_question = "Je pense que c'est l'un de ces mots: ";
                    for (size_t i = 0; i < proposed_words_list.size(); ++i) {
                        ai_question += std::to_string(i+1) + ") " + proposed_words_list[i];
                        if (i < proposed_words_list.size() - 1) {
                            ai_question += ", ";
                        }
                    }
                }
            }
        }
        
        if (is_guess && !proposed_word.empty()) {
            // Nettoyer le mot proposé
            proposed_word = cleanProposedWord(proposed_word, {"le ", "la ", "les ", "un ", "une ", "des ", "l'", "d'", "du "});
            
            // Vérifier si le mot a déjà été proposé
            if (proposed_words.find(proposed_word) != proposed_words.end()) {
                is_repeated_proposal = true;
                
                // Générer une question alternative
                std::cout << "⚠️ L'IA a proposé un mot déjà suggéré ('" << proposed_word << "'). Génération d'une nouvelle question..." << std::endl;
                pause(1500);
                
                // Si c'est la dernière question, forcer une proposition différente
                if (attempts == max_attempts_ai - 1) {
                    // Trouver un mot qui n'a pas encore été proposé
                    std::string fallback_word = "";
                    
                    // Générer quelques mots possibles basés sur les lettres confirmées
                    std::vector<std::string> potential_words;
                    
                    if (!first_letter.empty()) {
                        // Mots commençant par la première lettre
                        std::vector<std::string> common_words = {
                            "pomme", "porte", "piano", "plante", "pied", "poisson", "papier", "poche",
                            "pelle", "pont", "poulet", "plage", "pluie", "peigne", "pneu", "poudre"
                        };
                        
                        for (const auto& word : common_words) {
                            if (word[0] == first_letter[0] && proposed_words.find(word) == proposed_words.end() &&
                                std::find(rejected_words.begin(), rejected_words.end(), word) == rejected_words.end()) {
                                
                                // Vérifier que le mot contient les lettres confirmées et pas les lettres rejetées
                                bool valid = true;
                                for (char c : word) {
                                    if (rejected_letters.find(c) != rejected_letters.end()) {
                                        valid = false;
                                        break;
                                    }
                                }
                                
                                for (char c : confirmed_letters) {
                                    if (word.find(c) == std::string::npos) {
                                        valid = false;
                                        break;
                                    }
                                }
                                
                                if (valid) {
                                    potential_words.push_back(word);
                                }
                            }
                        }
                    }
                    
                    if (!potential_words.empty()) {
                        // Choisir un mot aléatoirement
                        std::random_device rd;
                        std::mt19937 gen(rd());
                        std::uniform_int_distribution<> dist(0, potential_words.size() - 1);
                        fallback_word = potential_words[dist(gen)];
                    } else {
                        // Si aucun mot ne correspond aux critères, utiliser un mot générique
                        fallback_word = "objet";
                    }
                    
                    ai_question = "Je pense que c'est '" + fallback_word + "'";
                    proposed_word = fallback_word;
                    is_repeated_proposal = false;
                } else {
                    // Générer une question sur une lettre non encore vérifiée
                    std::string fallback_question;
                    
                    // Trouver une lettre qui n'a pas encore été vérifiée
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (confirmed_letters.find(c) == confirmed_letters.end() && 
                            rejected_letters.find(c) == rejected_letters.end()) {
                            fallback_question = "Est-ce que le mot contient la lettre '" + std::string(1, c) + "' ?";
                    break;
                }
            }
                    
                    // Si toutes les lettres ont été vérifiées, poser une question générale
                    if (fallback_question.empty()) {
                        fallback_question = generateFallbackQuestion();
                    }
                    
                    ai_question = fallback_question;
                    is_guess = false;
                    proposed_word = "";
                }
            } 
            // Vérifier si le mot a déjà été rejeté
            else {
                bool is_rejected = false;
                for (const auto& word : rejected_words) {
                    if (word == proposed_word) {
                        is_rejected = true;
                        break;
                    }
                }
                
                if (is_rejected) {
                    is_repeated_proposal = true;
                    
                    // Générer une question alternative
                    std::cout << "⚠️ L'IA a proposé un mot déjà rejeté ('" << proposed_word << "'). Génération d'une nouvelle question..." << std::endl;
                    pause(1500);
                    
                    // Si c'est la dernière question, forcer une proposition différente
                    if (attempts == max_attempts_ai - 1) {
                        // Trouver un mot qui n'a pas encore été rejeté
                        std::string fallback_word = "";
                        
                        // Générer quelques mots possibles basés sur les lettres confirmées
                        std::vector<std::string> potential_words;
                        
                        if (!first_letter.empty()) {
                            // Mots commençant par la première lettre
                            std::vector<std::string> common_words = {
                                "pomme", "porte", "piano", "plante", "pied", "poisson", "papier", "poche",
                                "pelle", "pont", "poulet", "plage", "pluie", "peigne", "pneu", "poudre"
                            };
                            
                            for (const auto& word : common_words) {
                                if (word[0] == first_letter[0] && 
                                    std::find(rejected_words.begin(), rejected_words.end(), word) == rejected_words.end()) {
                                    
                                    // Vérifier que le mot contient les lettres confirmées et pas les lettres rejetées
                                    bool valid = true;
                                    for (char c : word) {
                                        if (rejected_letters.find(c) != rejected_letters.end()) {
                                            valid = false;
                                            break;
                                        }
                                    }
                                    
                                    for (char c : confirmed_letters) {
                                        if (word.find(c) == std::string::npos) {
                                            valid = false;
                                            break;
                                        }
                                    }
                                    
                                    if (valid) {
                                        potential_words.push_back(word);
                                    }
                                }
                            }
                        }
                        
                        if (!potential_words.empty()) {
                            // Choisir un mot aléatoirement
                            std::random_device rd;
                            std::mt19937 gen(rd());
                            std::uniform_int_distribution<> dist(0, potential_words.size() - 1);
                            fallback_word = potential_words[dist(gen)];
                        } else {
                            // Si aucun mot ne correspond aux critères, utiliser un mot générique
                            fallback_word = "objet";
                        }
                        
                        ai_question = "Je pense que c'est '" + fallback_word + "'";
                        proposed_word = fallback_word;
                        is_repeated_proposal = false;
                    } else {
                        // Générer une question sur une caractéristique du mot
                        std::vector<std::string> fallback_questions = {
                            "Est-ce que c'est un objet qu'on trouve à la maison ?",
                            "Est-ce que c'est quelque chose qu'on utilise tous les jours ?",
                            "Est-ce que c'est plus grand qu'une boîte à chaussures ?",
                            "Est-ce que c'est lié à la technologie ?",
                            "Est-ce que c'est naturel (non fabriqué par l'homme) ?"
                        };
                        
                        std::random_device rd;
                        std::mt19937 gen(rd());
                        std::uniform_int_distribution<> dist(0, fallback_questions.size() - 1);
                        
                        ai_question = fallback_questions[dist(gen)];
                        is_guess = false;
                        proposed_word = "";
                    }
                }
            }
        }
        
        // Vérifier si la question a déjà été posée (pour les questions non-propositions)
        if (!is_guess && !ai_question.empty()) {
            std::string normalized_question = normalizeWord(ai_question);
            
            // Vérifier si cette question (ou une question très similaire) a déjà été posée
            bool is_repeated_question = false;
            
            for (const auto& asked : asked_questions) {
                // Vérifier si les questions sont similaires (même lettre, même catégorie, etc.)
                if (normalized_question == asked || 
                    (normalized_question.find("lettre") != std::string::npos && 
                     asked.find("lettre") != std::string::npos && 
                     normalized_question.find_first_of("abcdefghijklmnopqrstuvwxyz") == 
                     asked.find_first_of("abcdefghijklmnopqrstuvwxyz"))) {
                    
                    is_repeated_question = true;
                    break;
                }
            }
            
            if (is_repeated_question) {
                std::cout << "⚠️ L'IA a posé une question déjà posée. Génération d'une nouvelle question..." << std::endl;
                pause(1500);
                
                // Générer une question alternative
                std::string fallback_question;
                
                // Trouver une lettre qui n'a pas encore été vérifiée
                for (char c = 'a'; c <= 'z'; c++) {
                    std::string letter_str = std::string(1, c);
                    if (confirmed_letters.find(c) == confirmed_letters.end() && 
                        rejected_letters.find(c) == rejected_letters.end() &&
                        normalized_question.find(letter_str) == std::string::npos) {
                        
                        // Vérifier que cette lettre n'a pas déjà été demandée
                        bool already_asked = false;
                        for (const auto& asked : asked_questions) {
                            if (asked.find("lettre") != std::string::npos && 
                                asked.find(letter_str) != std::string::npos) {
                                already_asked = true;
                                break;
                            }
                        }
                        
                        if (!already_asked) {
                            fallback_question = "Est-ce que le mot contient la lettre '" + letter_str + "' ?";
                            break;
                        }
                    }
                }
                
                // Si toutes les lettres ont été vérifiées, poser une question générale
                if (fallback_question.empty()) {
                    fallback_question = generateFallbackQuestion();
                    
                    // Vérifier que cette question n'a pas déjà été posée
                    std::string normalized_fallback = normalizeWord(fallback_question);
                    while (asked_questions.find(normalized_fallback) != asked_questions.end()) {
                        fallback_question = generateFallbackQuestion();
                        normalized_fallback = normalizeWord(fallback_question);
                    }
                }
                
                ai_question = fallback_question;
            }
        }
        
        // Si ce n'est pas une proposition répétée et que c'est une proposition valide
        if (!is_repeated_proposal && is_guess && !proposed_word.empty()) {
            // Ajouter le mot à la liste des mots proposés
            proposed_words.insert(proposed_word);
            proposal_count++;
            
            // Reformater la proposition pour qu'elle soit claire
            if (is_multi_guess && !proposed_words_list.empty()) {
                ai_question = "Je pense que c'est l'un de ces mots: ";
                for (size_t i = 0; i < proposed_words_list.size(); ++i) {
                    ai_question += std::to_string(i+1) + ") " + proposed_words_list[i];
                    if (i < proposed_words_list.size() - 1) {
                        ai_question += ", ";
                    }
                }
            } else {
                ai_question = "Je pense que c'est '" + proposed_word + "'";
            }
        }
        
        // Ajouter la question à l'ensemble des questions posées
        asked_questions.insert(normalizeWord(ai_question));
        
        // Afficher la question actuelle de l'IA
        std::cout << "\nQuestion " << (attempts + 1) << "/" << max_attempts_ai << ": " << ai_question << std::endl;
        
        if (is_guess && !proposed_word.empty() && !is_repeated_proposal) {
            if (is_multi_guess && !proposed_words_list.empty()) {
                std::cout << "💡 L'IA propose plusieurs mots possibles. Si l'un d'eux est correct, répondez 'trouve'." << std::endl;
                std::cout << "Sinon, répondez 'non' pour tous les rejeter, ou 'oui' si l'un des mots est proche." << std::endl;
            } else {
            std::cout << "💡 L'IA propose le mot: " << proposed_word << std::endl;
            std::cout << "Si c'est correct, répondez 'trouve', sinon 'oui' ou 'non'." << std::endl;
            }
        }
        
        std::cout << "Votre réponse: ";
        std::getline(std::cin, user_answer);
        
        // Convertir en minuscules
        std::string user_answer_lower = user_answer;
        std::transform(user_answer_lower.begin(), user_answer_lower.end(), user_answer_lower.begin(),
                      [](unsigned char c){ return std::tolower(c); });
        
        if (user_answer_lower == "abandonner") {
            std::cout << "Partie abandonnée." << std::endl;
            pause(2000);
            game_state = GameState::INIT;
            return;
        } else if (user_answer_lower == "trouve") {
            std::cout << "🎉 L'IA a trouvé votre mot !" << std::endl;
            if (!proposed_word.empty()) {
                std::cout << "Le mot était: " << proposed_word << std::endl;
            } else if (is_multi_guess && !proposed_words_list.empty()) {
                std::cout << "Le mot était l'un de ces mots: ";
                for (size_t i = 0; i < proposed_words_list.size(); ++i) {
                    std::cout << proposed_words_list[i];
                    if (i < proposed_words_list.size() - 1) {
                        std::cout << ", ";
                    }
                }
                std::cout << std::endl;
                
                std::cout << "Quel était exactement votre mot ? ";
                std::string player_word;
                std::getline(std::cin, player_word);
                std::cout << "Merci ! L'IA a bien deviné '" << player_word << "'." << std::endl;
            } else {
                std::cout << "Quel était votre mot ? ";
                std::string player_word;
                std::getline(std::cin, player_word);
                std::cout << "Merci ! L'IA a bien deviné '" << player_word << "'." << std::endl;
            }
            score_ai++;
            game_won = true;
            ai_questions.push_back(ai_question);
            user_answers.push_back(user_answer);
            pause(2000);
        } else {
            // Traiter la réponse de l'utilisateur avec notre nouvelle fonction
            std::string processed_answer = chatbot.cleanResponseForDisplay(user_answer);
            
            // Si la réponse traitée est "oui" ou "non", l'utiliser
            if (processed_answer == "Oui" || processed_answer == "Non") {
                user_answer = processed_answer;
                user_answer_lower = processed_answer == "Oui" ? "oui" : "non";
            } else if (user_answer_lower != "oui" && user_answer_lower != "non") {
                // Si la réponse n'est pas claire, utiliser forceYesNoResponse pour obtenir une réponse claire
                // Reformuler la question pour demander une réponse claire
                std::string reformulated_question = "Pour la question \"" + ai_question + 
                                                  "\", ta réponse \"" + user_answer + 
                                                  "\" doit être soit 'oui' soit 'non'. Laquelle choisir ?";
                
                std::string forced_answer = chatbot.forceYesNoResponse(reformulated_question);
                
                if (forced_answer == "oui" || forced_answer == "non") {
                    // Informer l'utilisateur que sa réponse a été interprétée
                    std::cout << "❓ Votre réponse a été interprétée comme: " << 
                        (forced_answer == "oui" ? "Oui" : "Non") << std::endl;
                    user_answer = forced_answer == "oui" ? "Oui" : "Non";
                    user_answer_lower = forced_answer;
                    pause(1500);
                } else {
                    std::cout << "❌ Veuillez répondre par 'oui', 'non', 'trouve' ou 'abandonner'." << std::endl;
                    pause(1500);
                    continue; // Ne pas compter cette tentative
                }
            }
            
            // Enregistrer la question et la réponse
            ai_questions.push_back(ai_question);
            user_answers.push_back(user_answer);
            
            // Si c'était une proposition et que la réponse est non, ajouter à la liste des mots rejetés
            if (is_guess && !proposed_word.empty() && user_answer_lower == "non") {
                rejected_words.push_back(proposed_word);
                
                // Si c'était une proposition multiple, ajouter tous les mots proposés à la liste des rejetés
                if (is_multi_guess && !proposed_words_list.empty()) {
                    for (const auto& word : proposed_words_list) {
                        if (word != proposed_word && 
                            std::find(rejected_words.begin(), rejected_words.end(), word) == rejected_words.end()) {
                            rejected_words.push_back(word);
                        }
                    }
                }
            }
            
            // Extraire les informations de la question et de la réponse
            extractInformation(ai_question, user_answer_lower, confirmed_letters, rejected_letters, 
                              first_letter, word_length, is_concrete, is_guess, proposed_word, rejected_words);
            
            // Construire le prompt pour la prochaine question avec l'historique complet et formaté
            std::string next_prompt = buildNextPrompt(ai_questions, user_answers, confirmed_letters, 
                                                    rejected_letters, first_letter, word_length, 
                                                    is_concrete, rejected_words, attempts, proposal_count);
            
            // Obtenir la prochaine question
            ai_question = chatbot.sendRequest(next_prompt);
            
            // Nettoyer et formater la question
            ai_question = formatQuestion(ai_question);
        }
        
        attempts++;
    }
    
    // Afficher le résultat final
    clearScreen();
    std::cout << "\n🎲 --- Mode: L'IA devine votre mot --- 🎲" << std::endl;
    
    // Afficher l'historique complet
    std::cout << "\nHistorique des échanges:" << std::endl;
    for (size_t i = 0; i < ai_questions.size(); ++i) {
        std::cout << "IA " << (i + 1) << ": " << ai_questions[i] << std::endl;
        std::cout << "Vous " << (i + 1) << ": " << user_answers[i] << std::endl;
    }
    
    if (!game_won) {
        std::cout << "\n⏰ L'IA n'a pas réussi à deviner votre mot en " << max_attempts_ai << " questions." << std::endl;
        std::cout << "Quel était votre mot ? ";
        std::string player_word;
        std::getline(std::cin, player_word);
        std::cout << "Merci ! Ce mot sera utilisé pour améliorer l'IA." << std::endl;
        score_player++;
    } else {
        std::cout << "\n🎉 L'IA a deviné votre mot avec succès !" << std::endl;
    }
    
    std::cout << "\nAppuyez sur Entrée pour continuer...";
    std::cin.get();
    game_state = GameState::INIT;
}

// Nouvelle fonction pour nettoyer et formater les questions
std::string Devinette::formatQuestion(const std::string& question) {
    std::string formatted = question;
    
    // Supprimer les espaces au début et à la fin
    while (!formatted.empty() && std::isspace(formatted.front())) {
        formatted.erase(0, 1);
    }
    while (!formatted.empty() && std::isspace(formatted.back())) {
        formatted.pop_back();
    }
    
    // Vérifier si la question fait référence à d'autres mots
    std::vector<std::string> reference_patterns = {
        "le mot \"", "le mot «", "le mot ''", "le mot '", 
        "du mot \"", "du mot «", "du mot ''", "du mot '",
        "comme \"", "comme «", "comme ''", "comme '",
        "tel que \"", "tel que «", "tel que ''", "tel que '"
    };
    
    bool has_reference = false;
    for (const auto& pattern : reference_patterns) {
        if (formatted.find(pattern) != std::string::npos) {
            has_reference = true;
            break;
        }
    }
    
    // Si la question fait référence à d'autres mots, la remplacer par une question générique
    if (has_reference) {
        return "Est-ce que c'est un objet concret ?";
    }
    
    // Vérifier si la question est une proposition multiple (format spécial pour la dernière question)
    std::string formatted_lower = formatted;
    std::transform(formatted_lower.begin(), formatted_lower.end(), formatted_lower.begin(),
                  [](unsigned char c){ return std::tolower(c); });
    
    // Vérifier plusieurs variantes possibles de la formulation pour les propositions multiples
    bool is_multi_guess = false;
    std::vector<std::string> multi_guess_patterns = {
        "je pense que c'est l'un de ces mots",
        "je pense que c'est lun de ces mots",
        "je pense que cest lun de ces mots",
        "je pense que c est l un de ces mots",
        "voici plusieurs propositions",
        "mes propositions sont",
        "je propose les mots suivants"
    };
    
    for (const auto& pattern : multi_guess_patterns) {
        if (formatted_lower.find(pattern) != std::string::npos) {
            is_multi_guess = true;
            break;
        }
    }
    
    if (is_multi_guess) {
        // Extraire les mots proposés
        std::vector<std::string> words;
        
        // Essayer d'abord le pattern numéroté standard
        std::regex word_pattern("\\d\\)\\s*([^,\\d\\)]+)");
        std::smatch matches;
        std::string::const_iterator search_start(formatted.cbegin());
        
        while (std::regex_search(search_start, formatted.cend(), matches, word_pattern)) {
            std::string word = matches[1];
            // Nettoyer le mot
            word.erase(0, word.find_first_not_of(" \t\n\r"));
            word.erase(word.find_last_not_of(" \t\n\r") + 1);
            
            words.push_back(word);
            search_start = matches.suffix().first;
        }
        
        // Si aucun mot n'a été trouvé avec le pattern standard, essayer d'extraire des mots séparés par des virgules
        if (words.empty()) {
            size_t pos = formatted_lower.find(":");
            if (pos != std::string::npos && pos + 1 < formatted_lower.length()) {
                std::string words_part = formatted.substr(pos + 1);
                std::regex alt_pattern("([a-zA-Z]+)");  // Simplification pour éviter les problèmes avec les caractères accentués
                std::smatch alt_matches;
                std::string::const_iterator alt_search_start(words_part.cbegin());
                
                while (std::regex_search(alt_search_start, words_part.cend(), alt_matches, alt_pattern)) {
                    std::string word = alt_matches[1];
                    // Nettoyer le mot
                    word.erase(0, word.find_first_not_of(" \t\n\r"));
                    word.erase(word.find_last_not_of(" \t\n\r") + 1);
                    
                    // Ne pas ajouter les mots trop courts ou les mots comme "et", "de", "des", etc.
                    std::vector<std::string> skip_words = {"et", "de", "des", "les", "ces", "un", "une", "le", "la"};
                    bool skip = false;
                    for (const auto& skip_word : skip_words) {
                        if (word == skip_word) {
                            skip = true;
                            break;
                        }
                    }
                    
                    if (!skip && word.length() >= 3) {
                        words.push_back(word);
                    }
                    
                    alt_search_start = alt_matches.suffix().first;
                }
            }
        }
        
        // Reformater la proposition multiple avec un format standard clair
        if (!words.empty()) {
            formatted = "Je pense que c'est l'un de ces mots: ";
            for (size_t i = 0; i < words.size(); ++i) {
                formatted += std::to_string(i+1) + ") " + words[i];
                if (i < words.size() - 1) {
                    formatted += ", ";
                }
            }
            
            return formatted;
        }
    }
    
    // Vérifier si la question commence par une formulation correcte
    std::vector<std::string> good_starts = {
        "Est-ce que", "Est ce que", "S'agit-il", "S'agit il", 
        "Le mot commence-t-il", "Le mot contient-il", "Je pense que c'est"
    };
    
    bool good_format = false;
    for (const auto& start : good_starts) {
        if (formatted.find(start) == 0) {
            good_format = true;
            break;
        }
    }
    
    // Si la question n'a pas un bon format et n'est pas une proposition, la reformater
    if (!good_format && formatted.find("Je pense que c'est") == std::string::npos) {
        formatted = "Est-ce que " + formatted;
        
        // Supprimer le point d'interrogation s'il y en a un au milieu
        size_t mid_question = formatted.find("?");
        if (mid_question != std::string::npos && mid_question < formatted.length() - 1) {
            formatted.replace(mid_question, 1, "");
        }
    }
    
    // Ajouter un point d'interrogation si nécessaire
    if (!formatted.empty() && formatted.back() != '?' && 
        formatted.find("Je pense que c'est") == std::string::npos &&
        formatted.find("Je pense que c'est l'un de ces mots") == std::string::npos) {
        formatted += " ?";
    }
    
    // Première lettre en majuscule
    if (!formatted.empty() && std::islower(formatted[0])) {
        formatted[0] = std::toupper(formatted[0]);
    }
    
    // Vérifier si la question demande une lettre déjà demandée (répétition)
    if (formatted.find("lettre") != std::string::npos) {
        // Extraire la lettre demandée
        char asked_letter = '\0';
        for (char c = 'a'; c <= 'z'; c++) {
            if (formatted.find(std::string(1, c)) != std::string::npos) {
                asked_letter = c;
                break;
            }
        }
        
        // Si on a trouvé une lettre, vérifier si elle a déjà été demandée
        if (asked_letter != '\0') {
            // Ici, on pourrait vérifier si cette lettre a déjà été demandée
            // Mais comme cette vérification est déjà faite dans aiGuessingRound,
            // on peut simplement laisser passer la question
        }
    }
    
    // Vérifier si la question est une répétition d'une question sur une catégorie
    // (Cette vérification est également faite dans aiGuessingRound)
    
    return formatted;
}

// Nouvelle fonction pour nettoyer les mots proposés
std::string Devinette::cleanProposedWord(const std::string& word, const std::vector<std::string>& articles) {
    std::string cleaned = word;
    
    // Supprimer le point d'interrogation et les espaces à la fin
    while (!cleaned.empty() && (cleaned.back() == '?' || 
                              cleaned.back() == '.' || 
                              cleaned.back() == ',' ||
                              cleaned.back() == ':' ||
                              cleaned.back() == ';' ||
                              std::isspace(cleaned.back()))) {
        cleaned.pop_back();
    }
    
    // Supprimer les guillemets et apostrophes
    cleaned.erase(std::remove(cleaned.begin(), cleaned.end(), '\''), cleaned.end());
    cleaned.erase(std::remove(cleaned.begin(), cleaned.end(), '"'), cleaned.end());
    
    // Supprimer les espaces au début et à la fin
    while (!cleaned.empty() && std::isspace(cleaned.front())) {
        cleaned.erase(0, 1);
    }
    while (!cleaned.empty() && std::isspace(cleaned.back())) {
        cleaned.pop_back();
    }
    
    // Supprimer les articles au début
    for (const auto& article : articles) {
        if (cleaned.length() > article.length() && 
            cleaned.substr(0, article.length()) == article) {
            cleaned = cleaned.substr(article.length());
            break;
        }
    }
    
    // Supprimer à nouveau les espaces au début après avoir retiré les articles
    while (!cleaned.empty() && std::isspace(cleaned.front())) {
        cleaned.erase(0, 1);
    }
    
    return cleaned;
}

// Nouvelle fonction pour générer une question de secours
std::string Devinette::generateFallbackQuestion() {
    std::vector<std::string> fallback_questions = {
        "Est-ce que c'est un objet concret ?",
        "Est-ce que c'est un être vivant ?",
        "Est-ce que c'est quelque chose qu'on peut manger ?",
        "Est-ce que c'est utilisé quotidiennement ?",
        "Est-ce que le mot commence par une voyelle ?",
        "Est-ce que le mot contient la lettre 'e' ?",
        "Est-ce que le mot a plus de 5 lettres ?",
        "Est-ce que c'est un objet qu'on trouve à la maison ?",
        "Est-ce que c'est quelque chose qu'on peut tenir dans une main ?",
        "Est-ce que c'est lié à la nature ?",
        "Est-ce que c'est fabriqué par l'homme ?",
        "Est-ce que c'est visible à l'œil nu ?",
        "Est-ce que c'est un objet électronique ?",
        "Est-ce que c'est utilisé pour le transport ?",
        "Est-ce que c'est utilisé dans la cuisine ?"
    };
    
    // Choisir une question aléatoire
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, fallback_questions.size() - 1);
    
    return fallback_questions[dist(gen)];
}

// Nouvelle fonction pour extraire les informations des questions et réponses
void Devinette::extractInformation(const std::string& question, const std::string& answer,
                                 std::set<char>& confirmed_letters, std::set<char>& rejected_letters,
                                 std::string& first_letter, int& word_length, bool& is_concrete,
                                 bool is_guess, const std::string& proposed_word, std::vector<std::string>& rejected_words) {
    std::string q_lower = question;
    std::transform(q_lower.begin(), q_lower.end(), q_lower.begin(),
                  [](unsigned char c){ return std::tolower(c); });
    
    bool is_yes = (answer == "oui" || answer == "Oui");
    bool is_no = (answer == "non" || answer == "Non");
    
    // Si ce n'est pas une réponse oui/non claire, ne pas extraire d'informations
    if (!is_yes && !is_no) {
        return;
    }
    
    // Extraire les informations sur les lettres
    if (q_lower.find("contient") != std::string::npos && q_lower.find("lettre") != std::string::npos) {
        for (char c = 'a'; c <= 'z'; c++) {
            if (q_lower.find(std::string(1, c)) != std::string::npos) {
                if (is_yes) {
                    confirmed_letters.insert(c);
                    
                    // Si une lettre est confirmée, elle ne peut pas être rejetée
                    rejected_letters.erase(c);
                } else if (is_no) {
                    rejected_letters.insert(c);
                    
                    // Si une lettre est rejetée, elle ne peut pas être confirmée
                    confirmed_letters.erase(c);
                }
                break; // On suppose qu'une seule lettre est demandée par question
            }
        }
    }
    
    // Extraire les informations sur la première lettre
    if (q_lower.find("commence par") != std::string::npos) {
        for (char c = 'a'; c <= 'z'; c++) {
            if (q_lower.find(std::string(1, c)) != std::string::npos) {
                if (is_yes) {
                    first_letter = std::string(1, c);
                    
                    // Si c'est la première lettre, elle est forcément dans le mot
                    confirmed_letters.insert(c);
                    rejected_letters.erase(c);
                } else if (is_no) {
                    // Si ce n'est pas la première lettre, on ne peut rien dire sur sa présence dans le mot
                    // Mais on peut ajouter cette information à une structure dédiée si nécessaire
                }
                break; // On suppose qu'une seule lettre est demandée par question
            }
        }
    }
    
    // Extraire les informations sur la longueur du mot
    if (q_lower.find("longueur") != std::string::npos || q_lower.find("lettres") != std::string::npos) {
        for (int len = 2; len <= 15; len++) {
            std::string len_str = std::to_string(len);
            if (q_lower.find(len_str) != std::string::npos) {
                if (is_yes) {
                    word_length = len;
                }
                break;
            }
        }
    }
    
    // Extraire les informations sur la nature du mot
    if (q_lower.find("concret") != std::string::npos) {
        is_concrete = is_yes;
    }
    
    // Extraire les informations sur d'autres caractéristiques (à développer si nécessaire)
    
    // Si c'était une proposition de mot et que la réponse est non, ajouter à la liste des mots rejetés
    if ((is_guess || q_lower.find("je pense que c'est") != std::string::npos) && is_no) {
        // Extraire le mot proposé de la question si non fourni explicitement
        std::string word_to_reject = proposed_word;
        if (word_to_reject.empty()) {
            size_t pos = q_lower.find("je pense que c'est");
            if (pos != std::string::npos) {
                word_to_reject = q_lower.substr(pos + 19); // Longueur de "je pense que c'est "
                // Nettoyer le mot extrait
                word_to_reject.erase(std::remove_if(word_to_reject.begin(), word_to_reject.end(), 
                                                  [](char c) { return c == '?' || c == '.' || c == '\'' || c == '"'; }), 
                                   word_to_reject.end());
                // Supprimer les espaces au début et à la fin
                while (!word_to_reject.empty() && std::isspace(word_to_reject.front())) {
                    word_to_reject.erase(0, 1);
                }
                while (!word_to_reject.empty() && std::isspace(word_to_reject.back())) {
                    word_to_reject.pop_back();
                }
            }
        }
        
        // Vérifier s'il s'agit d'une proposition multiple
        if (q_lower.find("je pense que c'est l'un de ces mots") != std::string::npos) {
            // Extraire tous les mots proposés
            std::regex word_pattern("\\d\\)\\s*([^,\\d\\)]+)");
            std::smatch matches;
            std::string::const_iterator search_start(q_lower.cbegin());
            
            while (std::regex_search(search_start, q_lower.cend(), matches, word_pattern)) {
                std::string word = matches[1];
                // Nettoyer le mot
                word.erase(0, word.find_first_not_of(" \t\n\r"));
                word.erase(word.find_last_not_of(" \t\n\r") + 1);
                
                // Vérifier si le mot est déjà dans la liste des mots rejetés
                bool already_rejected = false;
                for (const auto& rejected : rejected_words) {
                    if (rejected == word) {
                        already_rejected = true;
                        break;
                    }
                }
                
                if (!already_rejected && !word.empty()) {
                    rejected_words.push_back(word);
                }
                
                search_start = matches.suffix().first;
            }
        }
        // Sinon, traiter une proposition simple
        else if (!word_to_reject.empty()) {
            // Vérifier si le mot est déjà dans la liste des mots rejetés
            bool already_rejected = false;
            for (const auto& word : rejected_words) {
                if (word == word_to_reject) {
                    already_rejected = true;
                    break;
                }
            }
            
            if (!already_rejected) {
                rejected_words.push_back(word_to_reject);
            }
        }
    }
    
    // Si c'était une proposition acceptée, on pourrait ajouter des informations supplémentaires
    // Par exemple, extraire les lettres du mot accepté pour les ajouter aux lettres confirmées
    if ((is_guess || q_lower.find("je pense que c'est") != std::string::npos) && is_yes) {
        // Ici, on pourrait ajouter du code pour extraire des informations du mot accepté
        // Mais comme le jeu se termine généralement quand un mot est accepté,
        // ce code ne serait pas souvent exécuté
    }
    
    // Vérifier la cohérence des informations extraites
    // Par exemple, si une lettre est à la fois confirmée et rejetée, il y a une contradiction
    std::vector<char> contradictions;
    for (char c : confirmed_letters) {
        if (rejected_letters.find(c) != rejected_letters.end()) {
            contradictions.push_back(c);
        }
    }
    
    // Résoudre les contradictions en faveur des informations les plus récentes
    for (char c : contradictions) {
        // Si la question actuelle concerne cette lettre, utiliser la réponse actuelle
        if (q_lower.find(std::string(1, c)) != std::string::npos) {
            if (is_yes) {
                rejected_letters.erase(c);
            } else {
                confirmed_letters.erase(c);
            }
        }
        // Sinon, supprimer la lettre des deux ensembles pour éviter toute confusion
        else {
            confirmed_letters.erase(c);
            rejected_letters.erase(c);
        }
    }
}

// Nouvelle fonction pour construire le prompt pour la prochaine question
std::string Devinette::buildNextPrompt(const std::vector<std::string>& ai_questions,
                                     const std::vector<std::string>& user_answers,
                                     const std::set<char>& confirmed_letters,
                                     const std::set<char>& rejected_letters,
                                     const std::string& first_letter,
                                     int word_length,
                                     bool is_concrete,
                                     const std::vector<std::string>& rejected_words,
                                     int attempts,
                                     int proposal_count) {
    std::string prompt = "Tu es une IA jouant à un jeu de devinettes où tu dois deviner un mot auquel l'utilisateur pense. "
                       "Voici les règles STRICTES à suivre:\n\n"
                       "1. Tu dois poser des questions auxquelles on peut répondre par OUI ou NON uniquement\n"
                       "2. Formule TOUJOURS tes questions sous la forme: 'Est-ce que [question simple]?'\n"
                       "3. Ne fais JAMAIS référence à d'autres mots que celui que l'utilisateur pense\n"
                       "4. N'utilise JAMAIS de guillemets ou de citations dans tes questions\n"
                       "5. Ne demande JAMAIS si le mot est un certain mot spécifique sauf pour proposer une réponse finale\n"
                       "6. NE PROPOSE JAMAIS un mot qui a déjà été rejeté précédemment\n"
                       "7. Si tu proposes un mot et que la réponse est 'non', ce mot est définitivement éliminé\n"
                       "8. Ne pose JAMAIS deux fois la même question\n"
                       "9. Sois COHÉRENT avec toutes les informations déjà obtenues\n"
                       "10. Si tu détectes des contradictions dans les réponses, base-toi sur les réponses les plus récentes\n\n"
                       "EXEMPLES DE BONNES QUESTIONS:\n"
                       "- Est-ce que c'est un objet concret?\n"
                       "- Est-ce que c'est un animal?\n"
                       "- Est-ce que le mot commence par la lettre 'p'?\n"
                       "- Est-ce que le mot contient la lettre 'e'?\n\n"
                       "EXEMPLES DE MAUVAISES QUESTIONS (À ÉVITER ABSOLUMENT):\n"
                       "- Est-ce que le mot 'chat' est un animal? (Ne jamais référencer d'autres mots)\n"
                       "- Est-ce que \"table\" est un meuble? (Ne jamais utiliser de guillemets)\n"
                       "- Le mot 'maison' a-t-il 6 lettres? (Ne jamais référencer d'autres mots)\n\n"
                       "Commence par poser une question générale sur la nature du mot.";
    
    // Créer un résumé structuré de l'historique des questions et réponses
    prompt += "HISTORIQUE COMPLET DES ÉCHANGES:\n";
    
    // Variables pour détecter les contradictions et les questions répétées
    std::map<std::string, std::string> question_answers;
    std::set<std::string> asked_letters;
    std::set<std::string> categories_info;
    std::vector<std::pair<std::string, bool>> word_proposals;
    
    // Analyser l'historique pour extraire les informations clés
    for (size_t i = 0; i < ai_questions.size() && i < user_answers.size(); ++i) {
        std::string q = ai_questions[i];
        std::string a = user_answers[i];
        bool is_yes = (a == "Oui" || a == "oui");
        
        prompt += "Question " + std::to_string(i+1) + ": " + q + "\n";
        prompt += "Réponse " + std::to_string(i+1) + ": " + a + "\n\n";
        
        // Normaliser la question pour l'analyse
        std::string q_lower = q;
        std::transform(q_lower.begin(), q_lower.end(), q_lower.begin(),
                      [](unsigned char c){ return std::tolower(c); });
        
        // Vérifier si c'est une question sur une lettre
        if (q_lower.find("lettre") != std::string::npos) {
            for (char c = 'a'; c <= 'z'; c++) {
                std::string letter_str = std::string(1, c);
                if (q_lower.find(letter_str) != std::string::npos) {
                    asked_letters.insert(letter_str);
                    break;
                }
            }
        }
        
        // Vérifier si c'est une question sur une catégorie
        std::vector<std::string> categories = {
            "animal", "objet", "fruit", "légume", "plante", "véhicule", "meuble", 
            "vêtement", "instrument", "outil", "aliment", "boisson", "pays", "ville"
        };
        
        for (const auto& category : categories) {
            if (q_lower.find(category) != std::string::npos) {
                categories_info.insert(category + ": " + (is_yes ? "Oui" : "Non"));
                break;
            }
        }
        
        // Vérifier si c'est une proposition de mot
        if (q_lower.find("je pense que c'est") != std::string::npos) {
            size_t pos = q_lower.find("je pense que c'est");
            if (pos != std::string::npos) {
                std::string proposed_word = q_lower.substr(pos + 19); // Longueur de "je pense que c'est "
                // Nettoyer le mot proposé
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
                
                word_proposals.push_back(std::make_pair(proposed_word, is_yes));
            }
        }
        
        // Stocker la question et la réponse pour détecter les contradictions
        question_answers[q_lower] = a;
    }
    
    // Ajouter une analyse des contradictions
    prompt += "ANALYSE DES CONTRADICTIONS:\n";
    
    // Vérifier les contradictions dans les catégories
    bool has_contradictions = false;
    std::map<std::string, std::vector<std::string>> category_responses;
    
    for (const auto& cat_info : categories_info) {
        size_t pos = cat_info.find(": ");
        if (pos != std::string::npos) {
            std::string category = cat_info.substr(0, pos);
            std::string response = cat_info.substr(pos + 2);
            category_responses[category].push_back(response);
        }
    }
    
    for (const auto& cat_pair : category_responses) {
        if (cat_pair.second.size() > 1) {
            bool has_yes = false;
            bool has_no = false;
            for (const auto& resp : cat_pair.second) {
                if (resp == "Oui") has_yes = true;
                if (resp == "Non") has_no = true;
            }
            
            if (has_yes && has_no) {
                prompt += "- CONTRADICTION: Le mot a été identifié à la fois comme " + cat_pair.first + 
                          " et non " + cat_pair.first + ". Considère la réponse la plus récente comme correcte.\n";
                has_contradictions = true;
            }
        }
    }
    
    // Vérifier les questions répétées
    for (const auto& letter : asked_letters) {
        int count = 0;
        for (size_t i = 0; i < ai_questions.size(); ++i) {
            std::string q_lower = ai_questions[i];
            std::transform(q_lower.begin(), q_lower.end(), q_lower.begin(),
                          [](unsigned char c){ return std::tolower(c); });
            
            if (q_lower.find("lettre") != std::string::npos && 
                q_lower.find(letter) != std::string::npos) {
                count++;
            }
        }
        
        if (count > 1) {
            prompt += "- RÉPÉTITION: La lettre '" + letter + "' a été demandée " + 
                      std::to_string(count) + " fois. Évite de répéter cette question.\n";
            has_contradictions = true;
        }
    }
    
    if (!has_contradictions) {
        prompt += "- Aucune contradiction majeure détectée dans l'historique.\n";
    }
    
    // Ajouter un résumé des informations connues
    prompt += "\nRÉSUMÉ DES INFORMATIONS CONNUES:\n";
    
    // Informations sur la nature du mot
    std::vector<std::string> nature_info;
    for (const auto& cat_info : categories_info) {
        if (cat_info.find(": Oui") != std::string::npos) {
            nature_info.push_back("- Le mot est un " + cat_info.substr(0, cat_info.find(": ")));
        }
    }
    
    if (!nature_info.empty()) {
        for (const auto& info : nature_info) {
            prompt += info + "\n";
        }
    } else {
        prompt += "- Pas d'information claire sur la nature du mot\n";
    }
    
    // Informations sur la longueur du mot
    if (word_length > 0) {
        prompt += "- Le mot a " + std::to_string(word_length) + " lettres\n";
    } else {
        prompt += "- Longueur du mot inconnue\n";
    }
    
    // Informations sur les lettres
    if (!first_letter.empty()) {
        prompt += "- Le mot commence par la lettre '" + first_letter + "'\n";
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
    
    // Informations sur les mots déjà proposés
    if (!word_proposals.empty()) {
        prompt += "- Propositions de mots précédentes:\n";
        for (const auto& proposal : word_proposals) {
            prompt += "  * '" + proposal.first + "': " + (proposal.second ? "Oui" : "Non") + "\n";
        }
    }
    
    if (!rejected_words.empty()) {
        prompt += "- Mots déjà proposés et REJETÉS (NE PAS REPROPOSER): ";
        for (const auto& word : rejected_words) {
            prompt += word + ", ";
        }
        prompt.pop_back(); prompt.pop_back();
        prompt += "\n";
    }
    
    // Déterminer la stratégie en fonction du nombre de questions restantes
    int questions_remaining = max_attempts_ai - attempts;
    bool should_propose = false;
    bool final_guess = false;
    
    // Si c'est la dernière question ou l'avant-dernière, forcer une proposition finale
    if (questions_remaining <= 2) {
        prompt += "\nPHASE FINALE - DERNIÈRE CHANCE: C'est ta dernière opportunité de deviner le mot!\n";
        should_propose = true;
        final_guess = true;
        
        // Instructions très précises pour le format de la proposition multiple
        prompt += "\nC'EST TA DERNIÈRE CHANCE! Propose 3 mots possibles qui correspondent à TOUTES les informations connues, en les classant par ordre de probabilité.\n";
        prompt += "UTILISE EXACTEMENT CE FORMAT (respecte les espaces et la ponctuation):\n";
        prompt += "Je pense que c'est l'un de ces mots: 1) [mot le plus probable], 2) [deuxième mot possible], 3) [troisième mot possible]\n";
        prompt += "IMPORTANT: Vérifie que TOUS les mots proposés:\n";
        prompt += "1. Correspondent à TOUTES les lettres confirmées\n";
        prompt += "2. Ne contiennent AUCUNE des lettres rejetées\n";
        prompt += "3. N'ont pas déjà été proposés et rejetés\n";
        prompt += "4. Sont des mots simples et concrets (pas de phrases ou expressions)\n";
    }
    // Si des contradictions ont été détectées, poser des questions de clarification
    else if (has_contradictions) {
        prompt += "\nPHASE CLARIFICATION: Des contradictions ont été détectées. Pose une question pour clarifier une information.\n";
        should_propose = false;
    }
    // Limiter le nombre de propositions en fonction du nombre de questions posées
    else if (attempts < 3) {
        // Phase 1: Catégorisation - Aucune proposition
        prompt += "\nPHASE 1 - CATÉGORISATION: Pose une question sur la nature générale du mot (objet, usage, taille, etc.).\n";
        should_propose = false;
    } else if (attempts < 6) {
        // Phase 2: Caractéristiques - Maximum 1 proposition si beaucoup d'indices
        prompt += "\nPHASE 2 - CARACTÉRISTIQUES: Pose une question sur des caractéristiques spécifiques ou des lettres du mot.\n";
        should_propose = (proposal_count == 0 && confirmed_letters.size() >= 3 && !first_letter.empty());
    } else if (attempts < 10) {
        // Phase 3: Lettres - Propositions occasionnelles
        prompt += "\nPHASE 3 - LETTRES: Continue à poser des questions sur des lettres spécifiques contenues dans le mot.\n";
        should_propose = (proposal_count < 2 && (attempts % 3 == 0) && confirmed_letters.size() >= 2);
    } else {
        // Phase 4: Propositions - Alterner entre questions et propositions
        prompt += "\nPHASE 4 - PROPOSITION: Tu peux maintenant alterner entre questions sur les lettres et propositions de mots.\n";
        should_propose = (attempts % 2 == 0);
    }
    
    // Si trop de propositions ont déjà été faites, forcer des questions
    if (proposal_count >= attempts / 2 && !final_guess) {
        should_propose = false;
        prompt += "\nPHASE INFORMATION: Tu as déjà fait beaucoup de propositions. Pose des questions pour obtenir plus d'informations.\n";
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
    if (final_guess) {
        prompt += "\nC'EST TA DERNIÈRE CHANCE! Propose 3 mots possibles qui correspondent à TOUTES les informations connues, en les classant par ordre de probabilité. Utilise exactement ce format:\n";
        prompt += "Je pense que c'est l'un de ces mots: 1) [mot le plus probable], 2) [deuxième mot possible], 3) [troisième mot possible]\n";
        prompt += "IMPORTANT: Vérifie que TOUS les mots proposés:\n";
        prompt += "1. Correspondent à TOUTES les lettres confirmées\n";
        prompt += "2. Ne contiennent AUCUNE des lettres rejetées\n";
        prompt += "3. N'ont pas déjà été proposés et rejetés\n";
    } else if (should_propose) {
        prompt += "\nTu as suffisamment d'informations pour proposer un mot. Propose UN SEUL MOT SIMPLE qui correspond aux indices, en utilisant exactement le format: 'Je pense que c'est [mot]'.\n";
        prompt += "IMPORTANT: Vérifie que ton mot n'a pas déjà été proposé et rejeté auparavant.\n";
    } else {
        prompt += "\nPose une question fermée (oui/non) pertinente pour obtenir plus d'informations sur le mot.\n";
        prompt += "IMPORTANT: Évite de poser des questions déjà posées précédemment.\n";
    }
    
    prompt += "Réponds avec UNE SEULE phrase, soit une question directe, soit une proposition de mot.";
    
    return prompt;
}

void Devinette::setDifficulty() {
    clearScreen();
    std::cout << "\n⚙️ --- Réglage de la difficulté --- ⚙️" << std::endl;
    std::cout << "1. Facile (16 questions pour le joueur, 15 pour l'IA)" << std::endl;
    std::cout << "2. Normal (12 questions pour le joueur, 12 pour l'IA)" << std::endl;
    std::cout << "3. Difficile (8 questions pour le joueur, 8 pour l'IA)" << std::endl;
    std::cout << "\nChoix: ";

    int choice = getIntInput(1, 3);
    difficulty_level = choice;

    switch (choice) {
        case 1:
            max_attempts_player = 16;
            max_attempts_ai = 15;
            break;
        case 2:
            max_attempts_player = 12;
            max_attempts_ai = 12;
            break;
        case 3:
            max_attempts_player = 8;
            max_attempts_ai = 8;
            break;
    }

    std::cout << "\nDifficulté réglée sur " << (difficulty_level == 1 ? "Facile" : (difficulty_level == 2 ? "Normal" : "Difficile")) << std::endl;
    std::cout << "Appuyez sur Entrée pour continuer...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Devinette::displayScore() {
    clearScreen();
    std::cout << "\n📊 --- Scores --- 📊" << std::endl;
    std::cout << "Joueur: " << score_player << " victoire(s)" << std::endl;
    std::cout << "IA: " << score_ai << " victoire(s)" << std::endl;
    
    if (score_player + score_ai > 0) {
        double win_rate = (static_cast<double>(score_player) / (score_player + score_ai)) * 100;
        std::cout << "Taux de victoire: " << std::fixed << std::setprecision(1) << win_rate << "%" << std::endl;
    }
    
    std::cout << "\nAppuyez sur Entrée pour continuer...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Devinette::displayHistory() {
    clearScreen();
    std::cout << "\n📜 --- Historique --- 📜" << std::endl;
    std::cout << "Fonction en développement" << std::endl;
    
    std::cout << "\nAppuyez sur Entrée pour continuer...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

bool Devinette::askPlayAgain() {
    clearScreen();
    std::cout << "\nVoulez-vous jouer une nouvelle partie ? (o/n): ";
    char response;
    std::cin >> response;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (response == 'o' || response == 'O') {
        game_state = GameState::INIT;
        return true;
    }
    
    return false;
}

void Devinette::displayGoodbye() {
    clearScreen();
    std::cout << "\n👋 Merci d'avoir joué au jeu de devinettes avec IA !" << std::endl;
    std::cout << "À bientôt !" << std::endl;
}

int Devinette::getIntInput(int min, int max) {
    int choice;
    while (!(std::cin >> choice) || choice < min || choice > max) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Entrée invalide. Veuillez entrer un nombre entre " << min << " et " << max << ": ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

bool Devinette::isValidQuestion(const std::string& question) {
    // Implémentation minimale
    return true;
}

bool Devinette::similarQuestions(const std::string& q1, const std::string& q2) {
    // Implémentation minimale
    return false;
}

void Devinette::displayHelp() {
    clearScreen();
    std::cout << "\n❓ --- Aide --- ❓" << std::endl;
    std::cout << "Comment jouer au jeu de devinettes:" << std::endl;
    std::cout << "\n🔹 Mode 'Devinez le mot de l'IA':" << std::endl;
    std::cout << "  - L'IA choisit un mot dans une catégorie" << std::endl;
    std::cout << "  - Posez des questions qui se répondent par oui/non" << std::endl;
    std::cout << "  - Quand vous pensez avoir trouvé, proposez directement le mot" << std::endl;
    std::cout << "  - Vous avez un nombre limité de questions selon la difficulté" << std::endl;
    
    std::cout << "\n🔹 Mode 'L'IA devine votre mot':" << std::endl;
    std::cout << "  - Pensez à un mot simple (nom commun concret)" << std::endl;
    std::cout << "  - L'IA vous pose des questions, répondez par oui ou non" << std::endl;
    std::cout << "  - Si l'IA devine votre mot, confirmez en répondant 'oui'" << std::endl;
    std::cout << "  - L'IA a un nombre limité de questions selon la difficulté" << std::endl;
    
    std::cout << "\nAppuyez sur Entrée pour continuer...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Devinette::toggleDebugMode() {
    debug_mode = !debug_mode;
    std::cout << "\nMode débogage " << (debug_mode ? "activé" : "désactivé") << "." << std::endl;
    std::cout << "Appuyez sur Entrée pour continuer...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

GameState Devinette::getGameState() const {
    return game_state;
}

int Devinette::getScorePlayer() const {
    return score_player;
}

int Devinette::getScoreAI() const {
    return score_ai;
}

bool Devinette::isGameWon() const {
    return false;  // Implémentation minimale
}

// Fonction pour normaliser un mot (supprimer les accents, les majuscules, etc.)
std::string Devinette::normalizeWord(const std::string& word) {
    std::string normalized = word;
    
    // Convertir en minuscules
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                  [](unsigned char c){ return std::tolower(c); });
    
    // Supprimer les caractères spéciaux et la ponctuation
    normalized.erase(std::remove_if(normalized.begin(), normalized.end(),
                                   [](char c) {
                                       return !std::isalnum(c) && c != ' ';
                                   }),
                    normalized.end());
    
    return normalized;
}