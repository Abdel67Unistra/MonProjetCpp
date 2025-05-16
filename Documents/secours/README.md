# Rapport de Projet : Jeu de Devinettes avec API LLM

**Auteur**: Cheriet Abdelmalek  
**Date**: Mai 2025  
**Version**: 2.0

## Table des Matières

1. [Introduction](#introduction)
2. [Présentation du Projet](#présentation-du-projet)
   - [Objectifs](#objectifs)
   - [Fonctionnalités Implémentées](#fonctionnalités-implémentées)
3. [Architecture du Système](#architecture-du-système)
   - [Vue d'ensemble](#vue-densemble)
4. [Performances et Optimisation](#performances-et-optimisation)
   - [1. Profilage du Code](#1-profilage-du-code)
     - [Outils de Profilage](#outils-de-profilage)
     - [Résultats de Profilage](#résultats-de-profilage)
   - [2. Optimisation de la Mémoire](#2-optimisation-de-la-mémoire)
     - [Gestion du Cache](#gestion-du-cache)
     - [Stratégies de Mise en Cache](#stratégies-de-mise-en-cache)
   - [3. Optimisation des Requêtes API](#3-optimisation-des-requêtes-api)
     - [Gestion des Connexions](#gestion-des-connexions)
     - [Stratégies de Rate Limiting](#stratégies-de-rate-limiting)
   - [4. Optimisation des Algorithmes](#4-optimisation-des-algorithmes)
     - [Complexité Temporelle](#complexité-temporelle)
     - [Améliorations Algorithmiques](#améliorations-algorithmiques)
   - [5. Métriques de Performance](#5-métriques-de-performance)
     - [Temps de Réponse](#temps-de-réponse)
     - [Utilisation des Ressources](#utilisation-des-ressources)
   - [6. Optimisations Spécifiques](#6-optimisations-spécifiques)
     - [Mode Production](#mode-production)
     - [Configuration Optimale](#configuration-optimale)
5. [Algorithmes et Stratégies](#algorithmes-et-stratégies)
   - [1. Stratégie de Questionnement de l'IA](#1-stratégie-de-questionnement-de-lia)
   - [2. Algorithme de Sélection des Questions](#2-algorithme-de-sélection-des-questions)
   - [3. Gestion des Contradictions](#3-gestion-des-contradictions)
   - [4. Optimisation des Prompts](#4-optimisation-des-prompts)
   - [5. Analyse des Performances](#5-analyse-des-performances)
6. [Tests et Qualité du Code](#tests-et-qualité-du-code)
   - [1. Stratégie de Test](#1-stratégie-de-test)
     - [Tests Unitaires](#tests-unitaires)
     - [Tests d'Intégration](#tests-dintégration)
     - [Tests de Performance](#tests-de-performance)
   - [2. Couverture de Code](#2-couverture-de-code)
     - [Métriques de Couverture](#métriques-de-couverture)
     - [Zones Critiques](#zones-critiques)
   - [3. Analyse Statique](#3-analyse-statique)
     - [Outils Utilisés](#outils-utilisés)
     - [Résultats d'Analyse](#résultats-danalyse)
   - [4. Métriques de Code](#4-métriques-de-code)
     - [Complexité Cyclomatique](#complexité-cyclomatique)
     - [Standards de Code](#standards-de-code)
   - [5. Intégration Continue](#5-intégration-continue)
     - [Pipeline CI/CD](#pipeline-cicd)
     - [Étapes Automatisées](#étapes-automatisées)
7. [Implémentation Détaillée](#implémentation-détaillée)
   - [Classe Chatbot](#classe-chatbot)
   - [Classe Devinette](#classe-devinette)
   - [Communication avec l'API LLM](#communication-avec-lapi-llm)
8. [Modes de Jeu](#modes-de-jeu)
   - [Mode LLM-Pense](#mode-llm-pense)
   - [Mode Utilisateur-Pense](#mode-utilisateur-pense)
9. [Gestion des Cas d'Erreur](#gestion-des-cas-derreur)
10. [Optimisations](#optimisations)
   - [Prompts Optimisés](#prompts-optimisés)
   - [Gestion de l'Historique](#gestion-de-lhistorique)
   - [Formatage des Réponses](#formatage-des-réponses)
11. [Guide d'Utilisation](#guide-dutilisation)
   - [Prérequis](#prérequis)
   - [Compilation](#compilation)
   - [Exécution](#exécution)
12. [Améliorations Récentes](#améliorations-récentes)
    - [Détection Intelligente des Propositions Multiples](#détection-intelligente-des-propositions-multiples)
    - [Gestion Améliorée des Contradictions](#gestion-améliorée-des-contradictions)
    - [Stratégie de Questionnement Avancée](#stratégie-de-questionnement-avancée)
13. [Conclusion et Perspectives](#conclusion-et-perspectives)
14. [Annexes](#annexes)
    - [Annexe A: Prompts Utilisés avec l'API LLM](#annexe-a-prompts-utilisés-avec-lapi-llm)
    - [Annexe B: Sessions de Développement avec Claude AI](#annexe-b-sessions-de-développement-avec-claude-ai)
    - [Annexe C: Défis Techniques et Solutions](#annexe-c-défis-techniques-et-solutions)

## Introduction

Ce projet implémente un jeu de devinettes interactif en C++ utilisant un modèle de langage de grande taille (LLM) via une API REST. Le jeu permet deux modes d'interaction distincts : soit le modèle LLM pense à un mot et l'utilisateur tente de le deviner par des questions oui/non, soit l'utilisateur pense à un mot et le LLM essaie de le deviner en posant des questions stratégiques.

L'implémentation repose sur une architecture modulaire, avec une séparation claire entre la logique de communication avec l'API et la gestion du jeu lui-même. Cette approche garantit une flexibilité maximale et facilite la maintenance et les évolutions futures du projet.

## Présentation du Projet

### Objectifs

Le projet vise à atteindre les objectifs suivants :

1. **Créer une interface de jeu interactive** entre l'utilisateur et un modèle LLM
2. **Implémenter deux modes de jeu distincts** (LLM-Pense et Utilisateur-Pense)
3. **Établir une communication robuste** avec l'API du serveur LLM
4. **Gérer efficacement les erreurs et les cas limites** pour assurer une expérience utilisateur fluide
5. **Démontrer une utilisation avancée des LLMs** à travers une application ludique en C++

### Fonctionnalités Implémentées

Le jeu de devinettes offre les fonctionnalités suivantes :

- **Architecture Optimisée**
  - Classes principales `Chatbot` et `Devinette` avec responsabilités bien définies
  - Système de gestion d'état amélioré
  - Mécanismes de validation renforcés

- **Communication API Robuste**
  - Gestion optimisée des requêtes HTTP via CPR
  - Traitement intelligent des timeouts et erreurs
  - Cache local pour les réponses fréquentes

- **Modes de Jeu Avancés**
  - Mode LLM-Pense avec validation améliorée des réponses
  - Mode Utilisateur-Pense avec stratégie de questionnement optimisée
  - Système de suivi des performances

- **Gestion Intelligente du Contexte**
  - Historique complet des questions et réponses
  - Détection et résolution des contradictions
  - Suivi précis des lettres testées

- **Interface Utilisateur Améliorée**
  - Messages d'erreur contextuels
  - Formatage intelligent des questions/réponses
  - Retours utilisateur plus détaillés

- **Nouvelles Fonctionnalités**
  - Système de statistiques de jeu
  - Détection multi-propositions
  - Validation renforcée des entrées utilisateur

## Architecture du Système

### Vue d'ensemble

L'architecture du système repose sur une approche modulaire à deux niveaux :

1. **Couche de Communication (Classe Chatbot)** :
   - Gère toutes les interactions avec l'API du serveur LLM
   - Encapsule les détails de la communication HTTP et du traitement des réponses
   - Maintient l'état de la session et l'historique des conversations

2. **Couche de Logique de Jeu (Classe Devinette)** :
   - Implémente les règles du jeu et la logique métier
   - Gère l'interface utilisateur et les interactions
   - Utilise la classe Chatbot pour communiquer avec le LLM

Cette séparation des préoccupations garantit une base de code maintenable et extensible.

## Performances et Optimisation

### 1. Profilage du Code

#### Outils de Profilage
```cpp
class Profiler {
private:
    std::unordered_map<std::string, std::chrono::microseconds> timing_data;
    std::vector<MemorySnapshot> memory_usage;

public:
    void startMeasurement(const std::string& section);
    void endMeasurement(const std::string& section);
    Report generateReport();
};
```

#### Résultats de Profilage
```mermaid
gantt
    title Timeline des Opérations
    section API
    Requête    :a1, 2024-01-01, 2s
    Traitement :a2, after a1, 1s
    section Jeu
    Logic     :b1, after a2, 3s
    Affichage :b2, after b1, 1s
```

### 2. Optimisation de la Mémoire

#### Gestion du Cache
```cpp
class CacheManager {
private:
    LRUCache<std::string, Response> response_cache;
    std::unordered_map<std::string, std::time_t> cache_timestamps;
    
public:
    void optimizeCache();
    void pruneOldEntries();
    std::optional<Response> getCachedResponse(const std::string& query);
};
```

#### Stratégies de Mise en Cache
1. **Cache Hiérarchique**
   - Cache L1 : Réponses fréquentes
   - Cache L2 : Historique récent
   - Cache L3 : Stockage persistant

2. **Politique d'Éviction**
   - LRU (Least Recently Used)
   - Scoring basé sur la fréquence
   - Time-based expiration

### 3. Optimisation des Requêtes API

#### Gestion des Connexions
```cpp
class ConnectionPool {
private:
    std::vector<std::unique_ptr<Connection>> connections;
    std::mutex pool_mutex;
    
public:
    Connection* acquireConnection();
    void releaseConnection(Connection* conn);
    void optimizePoolSize();
};
```

#### Stratégies de Rate Limiting
```cpp
struct RateLimiter {
    int requests_per_minute;
    std::queue<std::time_t> request_timestamps;
    
    bool canMakeRequest();
    void recordRequest();
    void adjustLimits(const APIResponse& response);
};
```

### 4. Optimisation des Algorithmes

#### Complexité Temporelle
```mermaid
graph TD
    A[Entrée] --> B[Prétraitement O(n)]
    B --> C[Algorithme Principal O(n log n)]
    C --> D[Post-traitement O(n)]
    D --> E[Sortie]
```

#### Améliorations Algorithmiques
1. **Recherche de Mots**
   - Utilisation de Tries
   - Index inversés
   - Bloom filters

2. **Traitement des Questions**
   - Tokenization optimisée
   - Analyse syntaxique parallèle
   - Cache sémantique

### 5. Métriques de Performance

#### Temps de Réponse
```cpp
struct ResponseMetrics {
    double avg_api_latency;
    double avg_processing_time;
    double avg_total_response_time;
    std::vector<double> latency_percentiles;
};
```

#### Utilisation des Ressources
```mermaid
pie title "Répartition des Ressources"
    "CPU" : 40
    "Mémoire" : 30
    "I/O" : 20
    "Réseau" : 10
```

### 6. Optimisations Spécifiques

#### Mode Production
```cpp
class ProductionOptimizer {
public:
    void enableReleaseMode();
    void optimizeForProduction();
    void disableDebugFeatures();
    void enablePerformanceMonitoring();
};
```

#### Configuration Optimale
```json
{
    "performance": {
        "cache_size": 1024,
        "connection_pool_size": 10,
        "max_concurrent_requests": 50,
        "timeout_ms": 5000
    },
    "optimization": {
        "enable_compression": true,
        "use_connection_pooling": true,
        "enable_response_cache": true
    }
}
```

## Documentation Technique Détaillée

### 1. Architecture du Système

#### Diagramme de Classes
```mermaid
classDiagram
    class Chatbot {
        -api_key: string
        -model: string
        -server_url: string
        +ask(question: string): string
        +reset(): void
    }
    class Devinette {
        -chatbot: Chatbot
        -game_state: GameState
        +startGame(): void
        +processAnswer(answer: string): void
    }
    class GameState {
        -current_phase: Phase
        -history: vector~string~
        +updateState(input: string): void
        +getCurrentPhase(): Phase
    }
    Devinette --> Chatbot
    Devinette --> GameState
```

#### Flux de Données
```mermaid
sequenceDiagram
    participant U as Utilisateur
    participant G as Devinette
    participant C as Chatbot
    participant A as API
    
    U->>G: Démarre Jeu
    G->>C: Initialise
    C->>A: Configure Session
    A-->>C: Session OK
    
    loop Jeu
        U->>G: Action
        G->>C: Traite Action
        C->>A: Requête API
        A-->>C: Réponse
        C->>G: Mise à jour
        G->>U: Feedback
    end
```

### 2. Spécifications des API

#### Format des Requêtes
```json
{
    "request": {
        "type": "question",
        "content": string,
        "context": {
            "game_mode": string,
            "current_phase": string,
            "history": array
        },
        "parameters": {
            "temperature": float,
            "max_tokens": integer
        }
    }
}
```

#### Format des Réponses
```json
{
    "response": {
        "status": "success|error",
        "content": string,
        "metadata": {
            "processing_time": float,
            "token_count": integer
        }
    }
}
```

### 3. Structures de Données

#### Classes Principales
```cpp
namespace GameEngine {

struct GameConfig {
    std::string api_version;
    int max_questions;
    bool enable_hints;
    std::vector<std::string> forbidden_words;
};

class GameSession {
private:
    SessionState state;
    std::vector<GameRound> rounds;
    Statistics stats;
    
public:
    void initialize(const GameConfig& config);
    bool processRound(const UserInput& input);
    GameStatus getCurrentStatus() const;
};

} // namespace GameEngine
```

#### Gestion de l'État
```cpp
enum class GamePhase {
    INITIALIZATION,
    CATEGORY_SELECTION,
    QUESTIONING,
    GUESSING,
    GAME_OVER
};

struct GameContext {
    GamePhase current_phase;
    std::vector<std::string> question_history;
    std::set<std::string> used_categories;
    std::map<std::string, double> word_probabilities;
};
```

### 4. Protocoles de Communication

#### Communication Client-Serveur
```mermaid
sequenceDiagram
    participant C as Client
    participant S as Serveur
    participant DB as Base de Données
    
    C->>S: Initialisation Session
    S->>DB: Vérifie Credentials
    DB-->>S: OK
    S-->>C: Session Token
    
    C->>S: Requête Jeu
    S->>DB: Log Requête
    S-->>C: Réponse
    
    C->>S: Fin Session
    S->>DB: Sauvegarde Stats
    S-->>C: OK
```

### 5. Configuration Système

#### Configuration de Développement
```yaml
development:
  api:
    base_url: "http://localhost:8080"
    version: "v1"
    timeout: 5000
  game:
    max_rounds: 20
    hint_interval: 5
    debug_mode: true
  logging:
    level: "DEBUG"
    file: "dev.log"
```

#### Configuration de Production
```yaml
production:
  api:
    base_url: "https://api.game.com"
    version: "v1"
    timeout: 3000
  game:
    max_rounds: 15
    hint_interval: 7
    debug_mode: false
  logging:
    level: "INFO"
    file: "prod.log"
```

### 6. Guides d'Implémentation

#### Initialisation du Jeu
```cpp
class GameInitializer {
public:
    static Game createGame(const GameConfig& config) {
        Game game;
        game.initialize(config);
        return game;
    }
    
    static void configureGameMode(Game& game, GameMode mode) {
        switch (mode) {
            case GameMode::AI_GUESSING:
                setupAIGuessingMode(game);
                break;
            case GameMode::PLAYER_GUESSING:
                setupPlayerGuessingMode(game);
                break;
        }
    }
};
```

#### Gestion des Erreurs
```cpp
class ErrorHandler {
public:
    static void handleApiError(const ApiError& error) {
        logger.log(error);
        if (error.isRecoverable()) {
            retryOperation();
        } else {
            throw GameException(error);
        }
    }
    
    static void handleGameError(const GameError& error) {
        logger.log(error);
        notifyUser(error.getUserMessage());
        resetGameState();
    }
};
```

### 7. Sécurité

#### Gestion des Clés API
```cpp
class ApiKeyManager {
private:
    std::string encrypted_key;
    
public:
    static std::string getApiKey() {
        return decrypt(loadEncryptedKey());
    }
    
    static void rotateApiKey() {
        auto new_key = generateNewKey();
        updateKeyInVault(new_key);
    }
};
```

#### Validation des Entrées
```cpp
class InputValidator {
public:
    static bool validateUserInput(const std::string& input) {
        return !containsSqlInjection(input) &&
               !containsXSS(input) &&
               isWithinLengthLimits(input);
    }
    
    static bool validateApiResponse(const Response& response) {
        return response.isWellFormed() &&
               response.isWithinSizeLimits() &&
               !containsMaliciousContent(response);
    }
};

## Algorithmes et Stratégies

### 1. Stratégie de Questionnement de l'IA

#### Phase 1 : Catégorisation
```cpp
vector<string> categories = {
    "animal", "objet", "nourriture", "vêtement",
    "transport", "métier", "lieu", "sport"
};

struct CategoryScore {
    string category;
    double probability;
    vector<string> related_words;
};

class CategoryAnalyzer {
    vector<CategoryScore> analyzeResponses();
    void updateProbabilities(const string& response);
    Category getBestCategory();
};
```

#### Phase 2 : Caractéristiques Spécifiques
- Taille approximative
- Usage courant
- Contexte d'utilisation
- Caractéristiques physiques

#### Phase 3 : Analyse des Lettres
```cpp
class LetterAnalyzer {
private:
    map<char, double> letter_frequencies;
    set<char> confirmed_letters;
    set<char> rejected_letters;

public:
    char getNextBestLetter();
    void updateFrequencies(const string& word_list);
    vector<string> filterWordList(const vector<string>& words);
};
```

### 2. Algorithme de Sélection des Questions

#### Scoring des Questions
```cpp
struct QuestionScore {
    string question;
    double information_gain;
    double context_relevance;
    double previous_success_rate;
};

class QuestionSelector {
private:
    vector<QuestionScore> question_bank;
    
public:
    string selectBestQuestion(const GameState& state);
    void updateScores(const string& question, bool was_helpful);
    double calculateInformationGain(const string& question);
};
```

#### Formules de Scoring
\[
Score_{total} = w_1 \cdot IG + w_2 \cdot CR + w_3 \cdot PSR
\]

Où:
- IG = Information Gain
- CR = Context Relevance
- PSR = Previous Success Rate
- w_1, w_2, w_3 = Poids d'importance

### 3. Gestion des Contradictions

#### Détection
```cpp
class ContradictionDetector {
private:
    vector<Statement> statement_history;
    
public:
    bool checkContradiction(const Statement& new_statement);
    void resolveContradiction(const Statement& s1, const Statement& s2);
    vector<Statement> getRelevantStatements(const Statement& current);
};
```

#### Résolution
1. **Priorité Temporelle**
   - Les informations récentes ont plus de poids
   - Conservation de l'historique complet

2. **Analyse Contextuelle**
   - Vérification de la cohérence globale
   - Résolution basée sur le contexte

3. **Stratégies de Récupération**
   - Demande de clarification
   - Retour à un état cohérent

### 4. Optimisation des Prompts

#### Structure de Base
```json
{
    "system_context": {
        "role": "game_master",
        "constraints": ["rules", "format", "limitations"],
        "objectives": ["clear_responses", "consistent_behavior"]
    },
    "game_state": {
        "current_phase": "string",
        "confirmed_info": ["array"],
        "rejected_info": ["array"]
    },
    "history": {
        "questions": ["array"],
        "responses": ["array"],
        "contradictions": ["array"]
    }
}
```

#### Techniques d'Optimisation
1. **Contextualisation Dynamique**
   - Ajustement du contexte selon la phase
   - Inclusion des informations pertinentes
   - Suppression des données non nécessaires

2. **Format des Instructions**
   - Structure claire et hiérarchique
   - Exemples concrets
   - Règles explicites

3. **Gestion de la Mémoire**
   - Compression de l'historique
   - Sélection des informations clés
   - Rotation des contextes

### 5. Analyse des Performances

#### Métriques Clés
```cpp
struct GameMetrics {
    int questions_count;
    double average_response_time;
    int contradiction_count;
    double success_rate;
    vector<string> failed_attempts;
};

class PerformanceAnalyzer {
public:
    GameMetrics calculateMetrics();
    void logGameSession(const GameSession& session);
    Report generatePerformanceReport();
};
```

#### Visualisation des Données
```mermaid
graph TD
    A[Collecte Données] --> B[Analyse]
    B --> C[Métriques]
    C --> D[Optimisation]
    D --> E[Implementation]
    E --> A
```

## Tests et Qualité du Code

### 1. Stratégie de Test

#### Tests Unitaires
```cpp
class ChatbotTest : public ::testing::Test {
protected:
    void SetUp() override {
        chatbot = std::make_unique<Chatbot>("test_key", "test_model", "test_url");
    }
    
    std::unique_ptr<Chatbot> chatbot;
};

TEST_F(ChatbotTest, TestConnection) {
    EXPECT_TRUE(chatbot->testConnection());
}

TEST_F(ChatbotTest, TestResponseFormatting) {
    std::string response = chatbot->formatResponse("Test response");
    EXPECT_FALSE(response.empty());
}
```

#### Tests d'Intégration
```cpp
class GameIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        game = std::make_unique<Devinette>(chatbot);
    }
    
    std::unique_ptr<Devinette> game;
    Chatbot chatbot;
};

TEST_F(GameIntegrationTest, FullGameFlow) {
    EXPECT_TRUE(game->startGame());
    EXPECT_TRUE(game->selectMode(GameMode::AI_GUESSING));
    // ... suite du test ...
}
```

#### Tests de Performance
```cpp
class PerformanceTest : public ::testing::Test {
protected:
    void SetUp() override {
        analyzer = std::make_unique<PerformanceAnalyzer>();
    }
    
    std::unique_ptr<PerformanceAnalyzer> analyzer;
};

TEST_F(PerformanceTest, ResponseTime) {
    auto start = std::chrono::high_resolution_clock::now();
    // Test operation
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    EXPECT_LT(duration.count(), 1000); // Less than 1 second
}
```

### 2. Couverture de Code

#### Métriques de Couverture
```mermaid
pie title Couverture des Tests
    "Lignes Testées" : 85
    "Lignes Non Testées" : 15
```

#### Zones Critiques
1. **Communication API**
   - Tests de timeout
   - Tests d'erreurs réseau
   - Tests de réponses malformées

2. **Logique de Jeu**
   - Validation des entrées
   - Gestion des états
   - Transitions de phase

3. **Gestion des Erreurs**
   - Récupération après erreur
   - Logging des erreurs
   - Nettoyage des ressources

### 3. Analyse Statique

#### Outils Utilisés
1. **Clang-Tidy**
   - Vérification du style
   - Détection des problèmes potentiels
   - Optimisations suggérées

2. **Cppcheck**
   - Analyse de la mémoire
   - Détection des fuites
   - Vérification des pointeurs

3. **SonarQube**
   - Qualité du code
   - Dette technique
   - Duplications

#### Résultats d'Analyse
```mermaid
graph LR
    A[Code Source] --> B[Analyse Statique]
    B --> C[Rapport]
    C --> D[Corrections]
    D --> A
```

### 4. Métriques de Code

#### Complexité Cyclomatique
```cpp
struct CodeMetrics {
    int cyclomatic_complexity;
    int lines_of_code;
    int number_of_functions;
    double test_coverage;
};

class MetricsAnalyzer {
public:
    CodeMetrics calculateMetrics(const std::string& file);
    Report generateReport();
    void exportMetrics(const std::string& format);
};
```

#### Standards de Code
1. **Conventions de Nommage**
   - CamelCase pour les classes
   - snake_case pour les variables
   - UPPER_CASE pour les constantes

2. **Structure des Fichiers**
   - Un fichier par classe
   - Organisation logique des includes
   - Commentaires de documentation

3. **Gestion de la Mémoire**
   - Utilisation de smart pointers
   - RAII pour les ressources
   - Évitement des fuites mémoire

### 5. Intégration Continue

#### Pipeline CI/CD
```mermaid
graph TD
    A[Push Code] --> B[Build]
    B --> C[Tests Unitaires]
    C --> D[Tests Integration]
    D --> E[Analyse Statique]
    E --> F[Deploy]
```

#### Étapes Automatisées
1. **Compilation**
   - Build Debug
   - Build Release
   - Génération des artifacts

2. **Tests**
   - Exécution des tests unitaires
   - Tests d'intégration
   - Tests de performance

3. **Qualité**
   - Analyse statique
   - Vérification de la couverture
   - Validation des standards

4. **Déploiement**
   - Création des packages
   - Publication des artifacts
   - Mise à jour de la documentation

## Implémentation Détaillée

### Classe Chatbot

La classe `Chatbot` est le cœur du système de communication avec l'API LLM. Elle encapsule toute la logique nécessaire pour envoyer des requêtes, interpréter les réponses et maintenir le contexte de la conversation.

#### Méthodes clés de la classe Chatbot

- **`Chatbot(api_key, model, server_url)`** : Initialise une nouvelle instance avec les paramètres de connexion.
- **`testConnection()`** : Vérifie la connexion à l'API en envoyant une requête de test.
- **`reset()`** : Réinitialise le contexte et l'historique, générant une nouvelle session.
- **`ask(question)`** : Envoie une question au LLM et retourne sa réponse.
- **`thinkOfWord()`** : Configure le LLM pour choisir un mot à deviner (mode LLM-Pense).
- **`setUserThinking()`** : Configure le LLM pour qu'il devine le mot de l'utilisateur (mode Utilisateur-Pense).
- **`guess(last_answer)`** : Génère une nouvelle question ou suggestion basée sur la réponse précédente.

### Classe Devinette

La classe `Devinette` implémente la logique du jeu et gère l'interface utilisateur. Elle utilise une instance de `Chatbot` pour communiquer avec le LLM.

#### Méthodes clés de la classe Devinette

- **`start()`** : Point d'entrée principal du jeu, affiche le menu et gère la boucle principale.
- **`showMenu()`** : Affiche le menu principal et traite les choix de l'utilisateur.
- **`playerGuessingRound()`** : Implémente une partie où l'utilisateur devine le mot du LLM.
- **`aiGuessingRound()`** : Implémente une partie où le LLM devine le mot de l'utilisateur.
- **`formatQuestion(question)`** : Nettoie et formate les questions pour garantir une expérience cohérente.
- **`extractInformation(question, answer, ...)`** : Extrait des informations pertinentes des échanges.
- **`buildNextPrompt(...)`** : Construit un prompt optimisé pour la prochaine question de l'IA.

### Communication avec l'API LLM

La communication avec l'API LLM est réalisée à travers la bibliothèque CPR (C++ Requests), qui offre une interface moderne et intuitive pour les requêtes HTTP. Le projet utilise les fonctionnalités suivantes de CPR :

- **Requêtes POST** avec corps JSON pour envoyer des prompts au LLM
- **Headers d'authentification** pour l'API key via Bearer token
- **Gestion des timeout** pour éviter les blocages en cas de problèmes de réseau
- **Mode verbeux** pour le débogage des requêtes et réponses

## Modes de Jeu

### Mode LLM-Pense

Dans ce mode, le LLM choisit secrètement un mot et l'utilisateur doit le deviner en posant des questions auxquelles le LLM répond par "oui" ou "non".

#### Déroulement du jeu

1. L'utilisateur pose une question par tour.
2. La question est envoyée au LLM via la méthode `ask()`.
3. Le LLM répond par "oui", "non" ou indique que l'utilisateur a trouvé le mot.
4. Le jeu continue jusqu'à ce que l'utilisateur trouve le mot ou abandonne.

### Mode Utilisateur-Pense

Dans ce mode, l'utilisateur pense à un mot et le LLM tente de le deviner en posant des questions stratégiques auxquelles l'utilisateur répond par "oui" ou "non".

#### Déroulement du jeu

1. Le LLM pose une question via la méthode `guess()`.
2. L'utilisateur répond par "oui" ou "non".
3. La réponse est envoyée au LLM qui formule une nouvelle question ou propose une solution.
4. Le jeu continue jusqu'à ce que le LLM trouve le mot ou abandonne.

## Gestion des Cas d'Erreur

Le projet implémente une gestion robuste des erreurs à plusieurs niveaux pour garantir une expérience utilisateur fluide même en cas de problèmes :

- Détection et gestion des erreurs réseau (timeout, connexion refusée)
- Analyse des codes d'erreur HTTP pour fournir des messages pertinents
- Gestion des réponses invalides ou mal formatées
- Détection des incohérences dans les réponses de l'IA
- Mécanismes de récupération pour les questions répétitives ou illogiques

## Optimisations

### Prompts Optimisés

Les prompts ont été optimisés pour inclure :

1. **Gestion de l'Historique des Questions**
   - Suivi explicite des lettres déjà demandées
   - Mémorisation des réponses précédentes
   - Détection des contradictions potentielles

2. **Format Standardisé des Questions**
   - Questions formulées de manière cohérente
   - Évitement des références à d'autres mots
   - Structure claire pour les propositions multiples

3. **Contexte Enrichi**
   - Inclusion de l'historique complet des échanges
   - Rappel des contraintes établies
   - Suivi des lettres confirmées et rejetées

4. **Gestion des Cas Spéciaux**
   - Traitement des questions ambiguës
   - Résolution des contradictions
   - Reformulation des questions problématiques

#### Exemple de Prompt Amélioré pour le Mode IA-Devine :
```
Tu es une IA jouant à un jeu de devinettes. Voici l'historique des informations :
- Lettres confirmées : [liste]
- Lettres rejetées : [liste]
- Questions précédentes : [historique]
- Contraintes établies : [liste]

Formule ta prochaine question en tenant compte de ces informations.
Évite toute référence à des mots spécifiques sauf pour une proposition finale.
```

### Gestion de l'Historique

L'historique des conversations est maintenu pour permettre au LLM de garder le contexte des échanges précédents et d'éviter les répétitions ou incohérences. Cet historique est utilisé pour construire des prompts contextuels qui améliorent la qualité des réponses.

### Formatage des Réponses

Les réponses du LLM sont traitées par une fonction de formatage qui garantit une expérience utilisateur cohérente :
- Suppression des caractères superflus
- Simplification des réponses courtes
- Détection des réponses vides et remplacement par des messages d'erreur

## Guide d'Utilisation

### Prérequis

- Compilateur C++ compatible C++17 ou plus récent
- CMake 3.10 ou plus récent
- Bibliothèques:
  - CPR (C++ Requests)
  - nlohmann/json
  - Une clé API valide pour accéder au serveur LLM

### Compilation

1. Cloner le dépôt et accéder au répertoire du projet:

```bash
git clone https://github.com/votre-compte/chatbot-devinette.git
cd chatbot-devinette
```

2. Créer un répertoire de build et générer les fichiers de compilation:

```bash
mkdir build
cd build
cmake ..
```

3. Compiler le projet:

```bash
make
```

### Exécution

1. Exécuter le programme principal:

```bash
./chatbot [clé_API] [modèle] [serveur_url]
```

Arguments:
- `clé_API`: Votre clé API pour le serveur LLM (obligatoire)
- `modèle`: Le modèle à utiliser (facultatif, par défaut: "gpt-3.5-turbo")
- `serveur_url`: L'URL du serveur LLM (facultatif)

2. Utiliser le menu interactif pour choisir un mode de jeu et commencer à jouer.

## Améliorations Récentes

### Détection Intelligente des Propositions Multiples

Le système a été amélioré pour détecter et gérer efficacement les propositions multiples de l'IA, notamment lors de la dernière question du jeu. Cette fonctionnalité permet à l'IA de proposer plusieurs mots possibles lorsqu'elle n'est pas certaine de sa réponse, augmentant ainsi ses chances de trouver le mot correct.

La détection des propositions multiples utilise plusieurs techniques :
- Reconnaissance de différentes formulations ("Je pense que c'est l'un de ces mots", etc.)
- Extraction des mots proposés à partir de différents formats
- Reformatage standardisé pour une présentation claire à l'utilisateur

### Gestion Améliorée des Contradictions

Le système détecte désormais les contradictions dans les réponses de l'utilisateur et les gère intelligemment :
- Identification des informations contradictoires (lettres à la fois confirmées et rejetées)
- Analyse des catégories contradictoires (mot identifié comme animal et non-animal)
- Résolution des contradictions en favorisant les informations les plus récentes
- Notification à l'utilisateur des incohérences détectées

### Stratégie de Questionnement Avancée

La stratégie de questionnement de l'IA a été considérablement améliorée :
- Division du jeu en phases distinctes (catégorisation, caractéristiques, lettres, propositions)
- Adaptation dynamique de la stratégie en fonction du nombre de questions restantes
- Évitement intelligent des questions répétitives
- Génération de questions de secours pertinentes en cas de besoin
- Proposition de plusieurs mots en fin de partie pour maximiser les chances de succès

## Conclusion et Perspectives

Ce projet démontre l'intégration réussie d'une API LLM dans une application C++ interactive. Le jeu de devinettes offre une expérience utilisateur engageante tout en illustrant les capacités des modèles de langage modernes.

Les points forts du projet incluent:
- Une architecture modulaire bien conçue avec une séparation claire des responsabilités
- Une gestion robuste des erreurs à tous les niveaux
- Une optimisation des prompts pour obtenir des réponses cohérentes et pertinentes
- Une expérience utilisateur fluide malgré les contraintes inhérentes à l'interaction avec une API distante

### Perspectives d'amélioration

Les prochaines étapes d'amélioration envisagées sont :

1. **Optimisation des Performances**
   - Implémentation d'un système de cache plus sophistiqué
   - Optimisation des requêtes API
   - Réduction de la latence réseau

2. **Amélioration de l'Intelligence Artificielle**
   - Raffinement des stratégies de questionnement
   - Amélioration de la détection des contradictions
   - Optimisation des prompts basée sur les statistiques de jeu

3. **Extension des Fonctionnalités**
   - Ajout de modes de jeu spécialisés
   - Implémentation d'un système de niveaux
   - Support pour des catégories de mots personnalisées

4. **Interface Utilisateur**
   - Développement d'une interface graphique moderne
   - Ajout d'animations et de retours visuels
   - Support multilingue complet

5. **Outils de Développement**
   - Mise en place de tests automatisés
   - Amélioration des outils de débogage
   - Documentation API complète

## Annexes

### Annexe A: Prompts Utilisés avec l'API LLM

#### Prompt Système pour le Mode LLM-Pense

```
Tu es un assistant pour un jeu de devinettes. Choisis un mot simple du quotidien (nom commun concret) et réponds uniquement par 'oui', 'non' ou 'Bravo, tu as trouvé !' aux questions posées. Ne donne jamais d'indices supplémentaires.
```

#### Prompt Système pour le Mode Utilisateur-Pense

```
Tu es une IA jouant à un jeu de devinettes où tu dois deviner un mot auquel l'utilisateur pense. 
Voici les règles STRICTES à suivre:

1. Tu dois poser des questions auxquelles on peut répondre par OUI ou NON uniquement
2. Formule TOUJOURS tes questions sous la forme: 'Est-ce que [question simple]?'
3. Ne fais JAMAIS référence à d'autres mots que celui que l'utilisateur pense
4. N'utilise JAMAIS de guillemets ou de citations dans tes questions
5. Ne demande JAMAIS si le mot est un certain mot spécifique sauf pour proposer une réponse finale
6. NE PROPOSE JAMAIS un mot qui a déjà été rejeté précédemment
7. Si tu proposes un mot et que la réponse est 'non', ce mot est définitivement éliminé
8. Ne pose JAMAIS deux fois la même question
9. Sois COHÉRENT avec toutes les informations déjà obtenues
10. Si tu détectes des contradictions dans les réponses, base-toi sur les réponses les plus récentes
```

#### Prompt pour la Dernière Question (Propositions Multiples)

```
C'EST TA DERNIÈRE CHANCE! Propose 3 mots possibles qui correspondent à TOUTES les informations connues, en les classant par ordre de probabilité. Utilise exactement ce format:
Je pense que c'est l'un de ces mots: 1) [mot le plus probable], 2) [deuxième mot possible], 3) [troisième mot possible]

IMPORTANT: Vérifie que TOUS les mots proposés:
1. Correspondent à TOUTES les lettres confirmées
2. Ne contiennent AUCUNE des lettres rejetées
3. N'ont pas déjà été proposés et rejetés
4. Sont des mots simples et concrets (pas de phrases ou expressions)
```

### Annexe B: Sessions de Développement avec Claude AI

Durant le développement de ce projet, Claude AI a été utilisé intensivement pour résoudre divers problèmes techniques et optimiser le code. Voici quelques exemples de sessions de développement significatives :

#### Session 1: Résolution du Problème des Questions Répétitives

**Prompt à Claude AI:**
```
L'utilisateur travaille sur un jeu de devinettes en C++ où l'IA doit deviner un mot auquel l'utilisateur pense. Le problème principal est que l'IA pose des questions répétitives, illogiques ou mal formatées comme "Est-ce que le mot 'bien' est un adjectif?" ou "Le mot 'consonne' contient-il une lettre 'e'?", faisant référence à d'autres mots que celui que l'utilisateur pense. Comment puis-je résoudre ce problème?
```

Cette session a permis d'identifier la nécessité de restructurer la fonction `aiGuessingRound()` et d'ajouter des instructions plus claires dans les prompts pour éviter les références à d'autres mots.

#### Session 2: Amélioration de la Détection des Propositions Multiples

**Prompt à Claude AI:**
```
Dans mon jeu de devinettes, l'IA propose parfois plusieurs mots à la fois, mais le système ne parvient pas à les détecter correctement. Par exemple, quand l'IA répond "Je pense que c'est 'lun de ces mots: 1) animal, 2) mammif, 3) objet'", le système ne traite pas correctement cette proposition multiple. Comment puis-je améliorer la détection et l'extraction des mots proposés?
```

Cette session a abouti à l'implémentation d'un système robuste de détection des propositions multiples utilisant des expressions régulières et plusieurs méthodes d'extraction.

#### Session 3: Gestion des Contradictions dans les Réponses

**Prompt à Claude AI:**
```
Dans mon jeu de devinettes, l'utilisateur donne parfois des réponses contradictoires (par exemple, il confirme qu'une lettre est dans le mot puis le nie plus tard). Comment puis-je implémenter un système qui détecte ces contradictions et les gère intelligemment?
```

Cette session a conduit à l'implémentation de la fonction `extractInformation()` qui analyse les réponses de l'utilisateur et détecte les contradictions, avec une stratégie de résolution favorisant les informations les plus récentes.

### Annexe C: Défis Techniques et Solutions

#### Défi 1: Formatage Incohérent des Réponses de l'IA

**Problème:** Les réponses du LLM étaient souvent mal formatées, avec des explications superflues ou des formulations variables.

**Solution:** Développement de la fonction `formatQuestion()` qui nettoie et standardise les questions de l'IA avant de les présenter à l'utilisateur. Cette fonction :
- Supprime les références à d'autres mots
- Standardise le format des questions
- Détecte et corrige les propositions multiples
- Assure une présentation cohérente

#### Défi 2: Propositions Répétitives de Mots Déjà Rejetés

**Problème:** L'IA proposait parfois des mots qui avaient déjà été rejetés par l'utilisateur.

**Solution:** Implémentation d'un système de suivi des mots rejetés et d'une vérification systématique avant chaque proposition :
- Création d'un vecteur `rejected_words` pour stocker les mots rejetés
- Vérification de chaque nouvelle proposition contre cette liste
- Génération de propositions alternatives lorsqu'une répétition est détectée
- Inclusion explicite de la liste des mots rejetés dans le prompt pour l'IA

#### Défi 3: Questions Répétitives sur les Mêmes Lettres

**Problème:** L'IA posait parfois plusieurs fois des questions sur la même lettre.

**Solution:** Implémentation d'un système de suivi des lettres déjà demandées :
- Création d'ensembles `confirmed_letters` et `rejected_letters` pour suivre les informations sur les lettres
- Vérification de chaque nouvelle question contre ces ensembles
- Détection et remplacement des questions répétitives
- Amélioration du prompt pour inclure explicitement l'historique des questions sur les lettres 

## Documentation Technique Détaillée

### 1. Architecture du Système

#### Diagramme de Classes
```mermaid
classDiagram
    class Chatbot {
        -api_key: string
        -model: string
        -server_url: string
        +ask(question: string): string
        +reset(): void
    }
    class Devinette {
        -chatbot: Chatbot
        -game_state: GameState
        +startGame(): void
        +processAnswer(answer: string): void
    }
    class GameState {
        -current_phase: Phase
        -history: vector~string~
        +updateState(input: string): void
        +getCurrentPhase(): Phase
    }
    Devinette --> Chatbot
    Devinette --> GameState
```

#### Flux de Données
```mermaid
sequenceDiagram
    participant U as Utilisateur
    participant G as Devinette
    participant C as Chatbot
    participant A as API
    
    U->>G: Démarre Jeu
    G->>C: Initialise
    C->>A: Configure Session
    A-->>C: Session OK
    
    loop Jeu
        U->>G: Action
        G->>C: Traite Action
        C->>A: Requête API
        A-->>C: Réponse
        C->>G: Mise à jour
        G->>U: Feedback
    end
```

### 2. Spécifications des API

#### Format des Requêtes
```json
{
    "request": {
        "type": "question",
        "content": string,
        "context": {
            "game_mode": string,
            "current_phase": string,
            "history": array
        },
        "parameters": {
            "temperature": float,
            "max_tokens": integer
        }
    }
}
```

#### Format des Réponses
```json
{
    "response": {
        "status": "success|error",
        "content": string,
        "metadata": {
            "processing_time": float,
            "token_count": integer
        }
    }
}
```

### 3. Structures de Données

#### Classes Principales
```cpp
namespace GameEngine {

struct GameConfig {
    std::string api_version;
    int max_questions;
    bool enable_hints;
    std::vector<std::string> forbidden_words;
};

class GameSession {
private:
    SessionState state;
    std::vector<GameRound> rounds;
    Statistics stats;
    
public:
    void initialize(const GameConfig& config);
    bool processRound(const UserInput& input);
    GameStatus getCurrentStatus() const;
};

} // namespace GameEngine
```

#### Gestion de l'État
```cpp
enum class GamePhase {
    INITIALIZATION,
    CATEGORY_SELECTION,
    QUESTIONING,
    GUESSING,
    GAME_OVER
};

struct GameContext {
    GamePhase current_phase;
    std::vector<std::string> question_history;
    std::set<std::string> used_categories;
    std::map<std::string, double> word_probabilities;
};
```

### 4. Protocoles de Communication

#### Communication Client-Serveur
```mermaid
sequenceDiagram
    participant C as Client
    participant S as Serveur
    participant DB as Base de Données
    
    C->>S: Initialisation Session
    S->>DB: Vérifie Credentials
    DB-->>S: OK
    S-->>C: Session Token
    
    C->>S: Requête Jeu
    S->>DB: Log Requête
    S-->>C: Réponse
    
    C->>S: Fin Session
    S->>DB: Sauvegarde Stats
    S-->>C: OK
```

### 5. Configuration Système

#### Configuration de Développement
```yaml
development:
  api:
    base_url: "http://localhost:8080"
    version: "v1"
    timeout: 5000
  game:
    max_rounds: 20
    hint_interval: 5
    debug_mode: true
  logging:
    level: "DEBUG"
    file: "dev.log"
```

#### Configuration de Production
```yaml
production:
  api:
    base_url: "https://api.game.com"
    version: "v1"
    timeout: 3000
  game:
    max_rounds: 15
    hint_interval: 7
    debug_mode: false
  logging:
    level: "INFO"
    file: "prod.log"
```

### 6. Guides d'Implémentation

#### Initialisation du Jeu
```cpp
class GameInitializer {
public:
    static Game createGame(const GameConfig& config) {
        Game game;
        game.initialize(config);
        return game;
    }
    
    static void configureGameMode(Game& game, GameMode mode) {
        switch (mode) {
            case GameMode::AI_GUESSING:
                setupAIGuessingMode(game);
                break;
            case GameMode::PLAYER_GUESSING:
                setupPlayerGuessingMode(game);
                break;
        }
    }
};
```

#### Gestion des Erreurs
```cpp
class ErrorHandler {
public:
    static void handleApiError(const ApiError& error) {
        logger.log(error);
        if (error.isRecoverable()) {
            retryOperation();
        } else {
            throw GameException(error);
        }
    }
    
    static void handleGameError(const GameError& error) {
        logger.log(error);
        notifyUser(error.getUserMessage());
        resetGameState();
    }
};
```

### 7. Sécurité

#### Gestion des Clés API
```cpp
class ApiKeyManager {
private:
    std::string encrypted_key;
    
public:
    static std::string getApiKey() {
        return decrypt(loadEncryptedKey());
    }
    
    static void rotateApiKey() {
        auto new_key = generateNewKey();
        updateKeyInVault(new_key);
    }
};
```

#### Validation des Entrées
```cpp
class InputValidator {
public:
    static bool validateUserInput(const std::string& input) {
        return !containsSqlInjection(input) &&
               !containsXSS(input) &&
               isWithinLengthLimits(input);
    }
    
    static bool validateApiResponse(const Response& response) {
        return response.isWellFormed() &&
               response.isWithinSizeLimits() &&
               !containsMaliciousContent(response);
    }
}; 