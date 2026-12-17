set(_AI_MCTS
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSEngine.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSEngine.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSNode.h
  ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSNode.cpp
)

set(_APPLICATION
  ${CMAKE_CURRENT_SOURCE_DIR}/Application/AIController.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Application/AIController.cpp
)

set(_COMMUNICATION
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolParser.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolParser.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolWriter.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Communication/ProtocolWriter.cpp
)

set(_CORE
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Game.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Game.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Move.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Move.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Cell.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Core/Cell.cpp
)

set(_OPTIMIZATION
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/ZobristHasher.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/ZobristHasher.cpp
)



set(_UTILS
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Logger.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Logger.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Timer.h
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Timer.cpp
)

add_executable(${CMAKE_PROJECT_NAME}
  main.cpp
  ${_AI_MCTS}
  ${_APPLICATION}
  ${_COMMUNICATION}
  ${_CORE}
  ${_OPTIMIZATION}
  ${_UTILS}
)

source_group(TREE ${CMAKE_SOURCE_DIR} FILES
  ${_AI_MCTS}
  ${_APPLICATION}
  ${_COMMUNICATION}
  ${_CORE}
  ${_OPTIMIZATION}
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
