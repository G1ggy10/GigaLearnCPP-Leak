// ------------------------------------------------------------
// ExampleMain.cpp
// ------------------------------------------------------------

#include <GigaLearnCPP/Learner.h>

// ---------- RLGymCPP headers indispensables ----------
#include <RLGymCPP/Rewards/Reward.h>               // classe de base Reward
#include <RLGymCPP/Rewards/ZeroSumReward.h>        // ZeroSumReward (lambda)
#include <RLGymCPP/TerminalConditions/NoTouchCondition.h>
#include <RLGymCPP/TerminalConditions/GoalScoreCondition.h>
#include <RLGymCPP/OBSBuilders/AdvancedObs.h>
#include <RLGymCPP/StateSetters/RandomState.h>
#include <RLGymCPP/ActionParsers/DefaultAction.h>

#include <RLGymCPP/Env.h>          // EnvCreateResult, WeightedReward, etc.
#include <RLGymCPP/Arena.h>        // Arena, GameMode, Team
#include <RLGymCPP/Report.h>       // Report (pour le callback)
#include <RLGymCPP/Action.h>       // Action (type passé à GetReward)
#include <RLGymCPP/GameState.h>    // GameState
#include <RLGymCPP/PlayerData.h>   // PlayerData
#include <RLGymCPP/Math/Vec.h>     // Vec, RS_MAX, etc.

#include <memory>                  // std::shared_ptr, std::make_shared
#include <vector>
#include <cstdlib>                 // rand()
#include <ctime>                   // time()
#include <iostream>
#include <string>

using namespace GGL;   // GigaLearnCPP
using namespace RLGC;  // RLGymCPP

// ------------------------------------------------------------
// 1️⃣  Rewards personnalisés
// ------------------------------------------------------------

// Reward : vitesse vers la balle
class VelocityBallReward : public Reward {
public:
    // Signature **exacte** de la classe de base
    // (state, player, prevAction) — l'ordre est important !
    float GetReward(const GameState& state,
                    const PlayerData& player,
                    const Action& /*prevAction*/) const override
    {
        Vec dirToBall = (state.ball.pos - player.pos).Normalized();
        // RS_MAX(x,0) = max(x,0) — macro fournie par RLGymCPP
        return RS_MAX(0.0f, player.vel.Dot(dirToBall)) * 0.001f;
    }
};

// Reward : touche balle (simple booléen)
class TouchReward : public Reward {
public:
    float GetReward(const GameState& /*state*/,
                    const PlayerData& player,
                    const Action& /*prevAction*/) const override
    {
        // player.ballTouchedStep vaut true pendant le step où la balle a été touchée
        return player.ballTouchedStep ? 0.1f : 0.0f;
    }
};

// Reward : touche aérienne (balles en l'air + joueur en l'air)
class AerialReward : public Reward {
public:
    float GetReward(const GameState& state,
                    const PlayerData& player,
                    const Action& /*prevAction*/) const override
    {
        if (!player.isOnGround &&               // le joueur est en l'air
            player.ballTouchedStep &&           // il a touché la balle
            state.ball.pos.z > 200.0f)          // la balle était haute
        {
            return 0.2f;
        }
        return 0.0f;
    }
};

// ------------------------------------------------------------
// 2️⃣  Fonction de création d'environnement (EnvCreateFunc)
// ------------------------------------------------------------
EnvCreateResult EnvCreateFunc(int /*index*/)
{
    // ---------- Rewards ----------
    std::vector<WeightedReward> rewards;

    // 1) Nos trois rewards personnalisés
    rewards.emplace_back(std::make_shared<VelocityBallReward>(), 1.0f);
    rewards.emplace_back(std::make_shared<TouchReward>(),        1.0f);
    rewards.emplace_back(std::make_shared<AerialReward>(),       1.0f);

    // 2) ZeroSumReward — on le crée avec une lambda qui renvoie 0.
    //    Vous pouvez remplacer la lambda par n'importe quelle fonction
    //    qui retourne un float (ex. la somme de vos rewards, etc.).
    auto zeroSum = std::make_shared<ZeroSumReward>([](const GameState&,
                                                      const PlayerData&) -> float
    {
        return 0.0f;          // aucune récompense supplémentaire
    });
    rewards.emplace_back(zeroSum, 1.0f);

    // ---------- Terminal conditions ----------
    std::vector<std::unique_ptr<TerminalCondition>> terminalConditions;
    terminalConditions.emplace_back(std::make_unique<NoTouchCondition>(5)); // 5 s sans toucher
    terminalConditions.emplace_back(std::make_unique<GoalScoreCondition>()); // but marqué

    // ---------- Arena (2 v 2) ----------
    const int playersPerTeam = 2;
    auto arena = Arena::Create(GameMode::SOCCAR);
    for (int i = 0; i < playersPerTeam; ++i) {
        arena->AddCar(Team::BLUE);
        arena->AddCar(Team::ORANGE);
    }

    // ---------- Assemblage du résultat ----------
    return EnvCreateResult{
        std::move(rewards),
        std::move(terminalConditions),
        std::make_shared<AdvancedObs>(),
        std::make_shared<DefaultAction>(),
        std::make_shared<RandomState>(),
        arena
    };
}

// ------------------------------------------------------------
// 3️⃣  Callback pour les rapports d'entraînement
// ------------------------------------------------------------
void TrainingCallback(const Report& report) {
    std::cout << "=== Training Report ===" << std::endl;
    std::cout << "Step: " << report.stepCount << std::endl;
    std::cout << "Episode: " << report.episodeCount << std::endl;
    std::cout << "Mean Reward: " << report.meanReward << std::endl;
    std::cout << "Episode Length: " << report.episodeLength << std::endl;
    std::cout << std::endl;
}

// ------------------------------------------------------------
// 4️⃣  MAIN - Fonction principale avec boucle d'entraînement
// ------------------------------------------------------------
int main(int argc, char* argv[])
{
    std::cout << "=== GigaLearnBot Training Started ===" << std::endl;
    
    // Seed pour la reproductibilité
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    try {
        // Configuration de l'entraînement
        LearnerConfig config;
        
        // Paramètres de base
        config.numEnvs = 4;                    // Nombre d'environnements parallèles
        config.maxSteps = 10000000;            // Nombre maximum de steps d'entraînement
        config.timestepsPerIteration = 2048;   // Steps par itération
        config.learningRate = 3e-4f;           // Taux d'apprentissage
        config.gamma = 0.99f;                  // Facteur de discount
        config.gae_lambda = 0.95f;             // GAE lambda
        
        // Paramètres PPO
        config.clipRange = 0.2f;               // Clipping range pour PPO
        config.valueClipRange = 0.2f;          // Clipping pour value function
        config.entropyCoeff = 0.01f;           // Coefficient d'entropie
        config.valueCoeff = 0.5f;              // Coefficient pour value loss
        config.maxGradNorm = 0.5f;             // Max gradient norm
        config.numEpochs = 10;                 // Époques par mise à jour
        config.batchSize = 64;                 // Taille des mini-batches
        
        // Paramètres de sauvegarde
        config.saveInterval = 100000;          // Sauvegarder tous les 100k steps
        config.logInterval = 1000;             // Logger tous les 1k steps
        
        // Gestion des checkpoints existants
        std::string checkpointPath = "";
        if (argc > 1) {
            checkpointPath = argv[1];
            std::cout << "Loading checkpoint from: " << checkpointPath << std::endl;
        } else {
            std::cout << "No checkpoint specified. Starting from scratch." << std::endl;
            std::cout << "Usage: " << argv[0] << " [checkpoint_path]" << std::endl;
        }
        
        // Créer le learner
        auto learner = std::make_unique<Learner>(config);
        
        // Charger le checkpoint si spécifié
        if (!checkpointPath.empty()) {
            try {
                learner->LoadCheckpoint(checkpointPath);
                std::cout << "Checkpoint loaded successfully!" << std::endl;
            } catch (const std::exception& e) {
                std::cerr << "Failed to load checkpoint: " << e.what() << std::endl;
                std::cerr << "Starting training from scratch..." << std::endl;
            }
        }
        
        // Enregistrer la fonction de création d'environnement
        learner->SetEnvCreateFunction(EnvCreateFunc);
        
        // Enregistrer le callback pour les rapports
        learner->SetReportCallback(TrainingCallback);
        
        std::cout << "Starting training loop..." << std::endl;
        std::cout << "Configuration:" << std::endl;
        std::cout << "  - Environments: " << config.numEnvs << std::endl;
        std::cout << "  - Max Steps: " << config.maxSteps << std::endl;
        std::cout << "  - Learning Rate: " << config.learningRate << std::endl;
        std::cout << "  - Save Interval: " << config.saveInterval << std::endl;
        std::cout << std::endl;
        
        // Démarrer l'entraînement
        learner->StartTraining();
        
        std::cout << "=== Training Completed Successfully ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Training failed with error: " << e.what() << std::endl;
        return -1;
    } catch (...) {
        std::cerr << "Training failed with unknown error!" << std::endl;
        return -2;
    }
    
    return 0;
}