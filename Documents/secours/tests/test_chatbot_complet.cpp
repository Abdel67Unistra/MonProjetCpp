#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Chatbot.hpp"
#include <string>
#include <vector>
#include <set>
#include <algorithm>

// Mock pour l'API du serveur LLM
class MockAPIResponse {
public:
    static std::string getSuccessResponse(const std::string& content) {
        return "{\"choices\":[{\"message\":{\"content\":\"" + content + "\"}}]}";
    }
    
    static std::string getErrorResponse(int code, const std::string& message) {
        return "{\"error\":{\"code\":" + std::to_string(code) + ",\"message\":\"" + message + "\"}}";
    }
};

// Classe de test pour Chatbot
class ChatbotTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Utiliser une URL fictive pour éviter les appels réseau réels pendant les tests
        chatbot = new Chatbot("test_key", "test-model", "http://localhost:8090/v1/chat/completions", true);
    }

    void TearDown() override {
        delete chatbot;
    }

    Chatbot* chatbot;
};

// Tests d'initialisation
TEST_F(ChatbotTest, InitialisationCorrect) {
    EXPECT_EQ(chatbot->getModel(), "test-model");
    EXPECT_EQ(chatbot->getApiKey(), "test_key");
    EXPECT_FALSE(chatbot->isConnected()); // Sans connexion réelle, devrait être false
}

// Tests de l'historique
TEST_F(ChatbotTest, HistoriqueInitialVide) {
    const auto& history = chatbot->getHistory();
    EXPECT_TRUE(history.empty());
}

TEST_F(ChatbotTest, ResetEffaceHistorique) {
    // Simuler une question pour avoir un historique
    chatbot->askQuestion("test question");
    
    // Reset devrait effacer l'historique
    chatbot->resetGame();
    const auto& history = chatbot->getHistory();
    EXPECT_TRUE(history.empty());
}

// Tests de normalisation des mots
TEST_F(ChatbotTest, NormalizeWordFonctionnement) {
    // Test indirect via la détection de similarité
    std::string word1 = "Télévision";
    std::string word2 = "television";
    
    // Nous nous attendons à ce que ces mots soient considérés comme similaires
    EXPECT_TRUE(chatbot->areSimilarWords(word1, word2));
    
    // Test avec ponctuation
    std::string word3 = "télé-vision!";
    EXPECT_TRUE(chatbot->areSimilarWords(word1, word3));
    
    // Test avec des mots différents
    std::string word4 = "ordinateur";
    EXPECT_FALSE(chatbot->areSimilarWords(word1, word4));
}

// Tests de détection de similarité des questions
TEST_F(ChatbotTest, DetectionQuestionsSimilaires) {
    std::string q1 = "Est-ce que le mot contient la lettre 'a'?";
    std::string q2 = "Est-ce que le mot contient la lettre a?";
    std::string q3 = "Le mot contient-il la lettre 'a'?";
    std::string q4 = "Est-ce que le mot contient la lettre 'b'?";
    
    // Questions identiques ou très similaires
    EXPECT_TRUE(chatbot->similarQuestions(q1, q2));
    EXPECT_TRUE(chatbot->similarQuestions(q1, q3));
    
    // Questions différentes (lettres différentes)
    EXPECT_FALSE(chatbot->similarQuestions(q1, q4));
}

// Tests de détection de contradictions
TEST_F(ChatbotTest, DetectionContradictions) {
    // Simuler un historique avec une contradiction
    chatbot->resetGame();
    
    // Ajouter une première question/réponse
    chatbot->askQuestion("Est-ce que le mot contient la lettre 'a'?");
    // Simuler la réponse "Oui"
    chatbot->getHistory().back().second = "Oui";
    
    // Vérifier qu'une contradiction est détectée
    EXPECT_TRUE(chatbot->detectContradiction("Est-ce que le mot contient la lettre 'a'?", "Non"));
    
    // Vérifier qu'une question différente ne génère pas de contradiction
    EXPECT_FALSE(chatbot->detectContradiction("Est-ce que le mot contient la lettre 'b'?", "Non"));
}

// Tests de formatage des questions
TEST_F(ChatbotTest, FormatageQuestions) {
    std::string question = "  Est-ce que c'est un animal?  ";
    std::string formatted = chatbot->formatQuestion(question);
    
    // Vérifier que les espaces en début et fin sont supprimés
    EXPECT_EQ(formatted, "Est-ce que c'est un animal?");
    
    // Vérifier qu'une référence à un autre mot est remplacée
    std::string question_ref = "Est-ce que c'est comme le mot \"chat\"?";
    std::string formatted_ref = chatbot->formatQuestion(question_ref);
    EXPECT_EQ(formatted_ref, "Est-ce que c'est un objet concret ?");
}

// Tests de génération de questions
TEST_F(ChatbotTest, GenerationQuestions) {
    // Configurer le chatbot pour le mode "utilisateur pense"
    chatbot->setThinking();
    
    // Simuler une première réponse de l'utilisateur
    std::string next_question = chatbot->guess("Oui");
    
    // Vérifier que la question générée n'est pas vide
    EXPECT_FALSE(next_question.empty());
    
    // Vérifier que la question est bien formatée (commence par "Est-ce que" ou similaire)
    bool well_formatted = 
        (next_question.find("Est-ce que") == 0) || 
        (next_question.find("Est ce que") == 0) ||
        (next_question.find("Je pense que") == 0) ||
        (next_question.find("S'agit-il") == 0);
    
    EXPECT_TRUE(well_formatted);
}

// Tests de la fonction thinkOfWord
TEST_F(ChatbotTest, ThinkOfWord) {
    chatbot->thinkOfWord();
    
    // Vérifier que le mot choisi n'est pas vide
    EXPECT_FALSE(chatbot->getChosenWord().empty());
    
    // Vérifier que la catégorie n'est pas vide
    EXPECT_FALSE(chatbot->getChosenCategory().empty());
}

// Tests de la fonction setUserThinking
TEST_F(ChatbotTest, SetUserThinking) {
    chatbot->setThinking();
    
    // Vérifier que l'état interne est correctement configuré
    // (test indirect via la génération d'une question)
    std::string first_question = chatbot->guess("");
    EXPECT_FALSE(first_question.empty());
    
    // La première question devrait être sur la nature du mot
    bool is_nature_question = 
        (first_question.find("animal") != std::string::npos) || 
        (first_question.find("objet") != std::string::npos) ||
        (first_question.find("concret") != std::string::npos);
    
    EXPECT_TRUE(is_nature_question);
}

// Tests de gestion des erreurs
TEST_F(ChatbotTest, GestionErreurs) {
    // Tester avec une URL invalide
    Chatbot badChatbot("", "", "http://invalidurl:12345");
    EXPECT_FALSE(badChatbot.checkConnection());
    EXPECT_FALSE(badChatbot.getLastError().empty());
    
    // Vérifier que l'erreur est correctement stockée
    std::string error = badChatbot.getLastError();
    EXPECT_FALSE(error.empty());
}

// Tests de détection des propositions multiples
TEST_F(ChatbotTest, DetectionPropositionsMultiples) {
    std::string multi_proposal = "Je pense que c'est l'un de ces mots: 1) chien, 2) chat, 3) souris";
    
    // Vérifier que la chaîne est détectée comme une proposition multiple
    bool is_multi = chatbot->isMultiProposal(multi_proposal);
    EXPECT_TRUE(is_multi);
    
    // Vérifier l'extraction des mots proposés
    std::vector<std::string> extracted = chatbot->extractProposedWords(multi_proposal);
    EXPECT_EQ(extracted.size(), 3);
    EXPECT_EQ(extracted[0], "chien");
    EXPECT_EQ(extracted[1], "chat");
    EXPECT_EQ(extracted[2], "souris");
    
    // Tester avec une formulation différente
    std::string alt_proposal = "Voici plusieurs propositions: chien, chat, souris";
    bool is_multi_alt = chatbot->isMultiProposal(alt_proposal);
    EXPECT_TRUE(is_multi_alt);
}

// Test de la stratégie de questionnement
TEST_F(ChatbotTest, StrategieQuestionnement) {
    chatbot->setThinking();
    
    // Phase 1: Questions générales
    std::string q1 = chatbot->guess("");
    EXPECT_FALSE(q1.empty());
    
    // Phase 2: Après quelques questions
    for (int i = 0; i < 3; i++) {
        chatbot->guess("Oui");
    }
    std::string q4 = chatbot->guess("Oui");
    EXPECT_FALSE(q4.empty());
    
    // Vérifier que les questions évoluent
    EXPECT_NE(q1, q4);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
} 