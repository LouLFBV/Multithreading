set(_AI_MCTS
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSBackpropagation.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSBackpropagation.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSEngine.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSEngine.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSExpansion.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSExpansion.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSNode.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSNode.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSSelection.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSSelection.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSSimulation.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSSimulation.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MoveGenerator.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MoveGenerator.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/Pathfinding.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/Pathfinding.cpp
)

set(_APPLICATION
  ${CMAKE_CURRENT_SOURCE_DIR}/Application/AIController.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Application/AIController.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Application/SearchConfig.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Application/SearchConfig.cpp
)

set(_COMMUNICATION
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolParser.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolParser.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolWriter.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolWriter.cpp
)

set(_CORE
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Game.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/GameRules.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/GameRules.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/GameState.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/GameState.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Move.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Move.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Pawn.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Pawn.cpp
)

set(_OPTIMIZATION
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/MemoryPool.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/MemoryPool.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/TranspositionTable.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/TranspositionTable.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/ZobristHasher.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/ZobristHasher.cpp
)

set(_PARALLEL
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/MCTSManager.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/MCTSManager.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/MCTSWorker.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/MCTSWorker.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/SearchContext.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/SearchContext.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/ThreadPool.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/ThreadPool.cpp
)

set(_TESTS
  # ${CMAKE_CURRENT_SOURCE_DIR}/Tests/Tests.h
)

set(_UTILS
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Logger.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Logger.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Statistics.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Statistics.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Timer.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Timer.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/IComposite.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/IComposite.cpp
)

add_executable(${CMAKE_PROJECT_NAME}
  main.cpp
  ${_AI_MCTS}
  ${_APPLICATION}
  ${_COMMUNICATION}
  ${_CORE}
  ${_OPTIMIZATION}
  ${_PARALLEL}
  ${_TESTS}
  ${_UTILS}
)

source_group(TREE ${CMAKE_SOURCE_DIR} FILES
  ${_AI_MCTS}
  ${_APPLICATION}
  ${_COMMUNICATION}
  ${_CORE}
  ${_OPTIMIZATION}
  ${_PARALLEL}
  ${_TESTS}
  ${_UTILS}
)

#Set the program's working directory to
#CMAKE_SOURCE_DIR when Visual Studio launches the program
# With: program working directory at \bor-3m-gamegear-s1p2-06
# Without: the program's working directory at \bor-3m-gamegear-s1p2-06\build-vs2022\CPU_Engine
set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES
  VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
  )

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)