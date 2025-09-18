#include <GigaLearnCPP/Learner.h>

#include <RLGymCPP/Rewards/CommonRewards.h>
#include <RLGymCPP/Rewards/ZeroSumReward.h>
#include <RLGymCPP/TerminalConditions/NoTouchCondition.h>
#include <RLGymCPP/TerminalConditions/GoalScoreCondition.h>
#include <RLGymCPP/OBSBuilders/DefaultObs.h>
#include <RLGymCPP/OBSBuilders/AdvancedObs.h>
#include <RLGymCPP/StateSetters/KickoffState.h>
#include <RLGymCPP/StateSetters/RandomState.h>
#include <RLGymCPP/ActionParsers/DefaultAction.h>

#include <iostream>
#include <string>
#include <exception>

using namespace GGL; // GigaLearn
using namespace RLGC; // RLGymCPP

// Create the RLGymCPP environment for each of our games
EnvCreateResult EnvCreateFunc(int index) {
    // These are ok rewards that will produce a scoring bot in ~100m steps
    std::vector<WeightedReward> rewards = {
        // Movement
        { new AirReward(), 0.25f },
        
        // Player-ball
        { new FaceBallReward(), 0.25f },
        { new VelocityPlayerToBallReward(), 4.f },
        { new StrongTouchReward(20, 100), 60 },
        
        // Ball-goal
        { new ZeroSumReward(new VelocityBallToGoalReward(), 1), 2.0f },
        
        // Boost
        { new PickupBoostReward(), 10.f },
        { new SaveBoostReward(), 0.2f },
        
        // Game events
        { new ZeroSumReward(new BumpReward(), 0.5f), 20 },
        { new ZeroSumReward(new DemoReward(), 0.5f), 80 },
        { new GoalReward(), 150 }
    };

    std::vector<TerminalCondition*> terminalConditions = {
        new NoTouchCondition(10),
        new GoalScoreCondition()
    };

    // Make the arena
    int playersPerTeam = 1;
    auto arena = Arena::Create(GameMode::SOCCAR);
    for (int i = 0; i < playersPerTeam; i++) {
        arena->AddCar(Team::BLUE);
        arena->AddCar(Team::ORANGE);
    }

    EnvCreateResult result = {};
    result.actionParser = new DefaultAction();
    result.obsBuilder = new AdvancedObs();
    result.stateSetter = new KickoffState();
    result.terminalConditions = terminalConditions;
    result.rewards = rewards;
    result.arena = arena;

    return result;
}

void StepCallback(Learner* learner, const std::vector<GameState>& states, Report& report) {
    // To prevent expensive metrics from eating at performance, we will only run them on 1/4th of steps
    bool doExpensiveMetrics = (rand() % 4) == 0;

    // Add our metrics
    for (auto& state : states) {
        if (doExpensiveMetrics) {
            for (auto& player : state.players) {
                report.AddAvg("Player/In Air Ratio", !player.isOnGround);
                report.AddAvg("Player/Ball Touch Ratio", player.ballTouchedStep);
                report.AddAvg("Player/Demoed Ratio", player.isDemoed);
                report.AddAvg("Player/Speed", player.vel.Length());

                Vec dirToBall = (state.ball.pos - player.pos).Normalized();
                report.AddAvg("Player/Speed Towards Ball", RS_MAX(0, player.vel.Dot(dirToBall)));

                report.AddAvg("Player/Boost", player.boost);

                if (player.ballTouchedStep)
                    report.AddAvg("Player/Touch Height", state.ball.pos.z);
            }
        }

        if (state.goalScored)
            report.AddAvg("Game/Goal Speed", state.ball.vel.Length());
    }
}

int main(int argc, char* argv[]) {
    // Initialize RocketSim with collision meshes
    std::string meshPath = "C:\\collision_meshes";
    
    // Check if user provided mesh path as argument
    if (argc > 2) {
        meshPath = argv[2];
        std::cout << "Using collision meshes from: " << meshPath << std::endl;
    } else {
        std::cout << "Using default collision meshes path: " << meshPath << std::endl;
        std::cout << "You can specify a different path as: " << argv[0] << " [checkpoint_path] [mesh_path]" << std::endl;
    }

    try {
        RocketSim::Init(meshPath.c_str());
        std::cout << "RocketSim initialized successfully!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed to initialize RocketSim: " << e.what() << std::endl;
        std::cerr << "Please make sure the collision meshes path is correct!" << std::endl;
        return -1;
    }

    // Make configuration for the learner
    LearnerConfig cfg = {};
    cfg.deviceType = LearnerDeviceType::GPU_CUDA;
    cfg.tickSkip = 8;
    cfg.actionDelay = cfg.tickSkip - 1;

    cfg.numGames = 256;
    cfg.randomSeed = 123;

    int tsPerItr = 50'000;
    cfg.ppo.tsPerItr = tsPerItr;
    cfg.ppo.batchSize = tsPerItr;
    cfg.ppo.miniBatchSize = 50'000;
    cfg.ppo.epochs = 1;
    cfg.ppo.entropyScale = 0.035f;
    cfg.ppo.gaeGamma = 0.99;
    cfg.ppo.policyLR = 1.5e-4;
    cfg.ppo.criticLR = 1.5e-4;

    cfg.ppo.sharedHead.layerSizes = { 256, 256 };
    cfg.ppo.policy.layerSizes = { 256, 256, 256 };
    cfg.ppo.critic.layerSizes = { 256, 256, 256 };

    auto optim = ModelOptimType::ADAM;
    cfg.ppo.policy.optimType = optim;
    cfg.ppo.critic.optimType = optim;
    cfg.ppo.sharedHead.optimType = optim;

    auto activation = ModelActivationType::RELU;
    cfg.ppo.policy.activationType = activation;
    cfg.ppo.critic.activationType = activation;
    cfg.ppo.sharedHead.activationType = activation;

    bool addLayerNorm = true;
    cfg.ppo.policy.addLayerNorm = addLayerNorm;
    cfg.ppo.critic.addLayerNorm = addLayerNorm;
    cfg.ppo.sharedHead.addLayerNorm = addLayerNorm;

    cfg.sendMetrics = true;
    cfg.renderMode = false;

    std::cout << "=== GigaLearnBot Training Configuration ===" << std::endl;
    std::cout << "Device: CUDA GPU" << std::endl;
    std::cout << "Games: " << cfg.numGames << std::endl;
    std::cout << "Timesteps per Iteration: " << tsPerItr << std::endl;
    std::cout << std::endl;

    // IMPORTANT: Configure checkpoint BEFORE creating the learner
    std::string checkpointPath = "";
    if (argc > 1) {
        checkpointPath = argv[1];
        cfg.checkpointPath = checkpointPath;  // Set in config BEFORE creating learner
        std::cout << "✓ Checkpoint configuré: " << checkpointPath << std::endl;
    } else {
        std::cout << "No checkpoint specified - starting from scratch" << std::endl;
        std::cout << "Usage: " << argv[0] << " [checkpoint_path] [mesh_path]" << std::endl;
    }

    try {
        // Create learner with config that includes checkpoint path
        Learner* learner = new Learner(EnvCreateFunc, cfg, StepCallback);

        std::cout << std::endl;
        std::cout << "=== Starting GigaLearnBot Training ===" << std::endl;
        std::cout << "Press Ctrl+C to stop training and save checkpoint" << std::endl;
        std::cout << std::endl;

        // Start learning!
        learner->Start();

        std::cout << "=== Training completed successfully! ===" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Training failed with error: " << e.what() << std::endl;
        return -1;
    }

    return EXIT_SUCCESS;
}