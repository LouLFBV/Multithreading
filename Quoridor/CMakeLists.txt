set(_AI_MCTS
  # ${CMAKE_CURRENT_SOURCE_DIR}/AI/MCTS/MCTSEngine.h
)

set(_APPLICATION
  # ${CMAKE_CURRENT_SOURCE_DIR}/Application/App.h
)

set(_CORE
  # ${CMAKE_CURRENT_SOURCE_DIR}/Core/Core.h
)

set(_OPTIMIZATION
  # ${CMAKE_CURRENT_SOURCE_DIR}/Optimization/Optimization.h
)

set(_PARALLEL
  # ${CMAKE_CURRENT_SOURCE_DIR}/Parallel/Parallel.h
)

set(_TESTS
  # ${CMAKE_CURRENT_SOURCE_DIR}/Tests/Tests.h
)

set(_UTILS
  # ${CMAKE_CURRENT_SOURCE_DIR}/Utils/Utils.h
)

add_executable(${CMAKE_PROJECT_NAME}
  main.cpp
  ${_AI_MCTS}
  ${_APPLICATION}
  ${_CORE}
  ${_OPTIMIZATION}
  ${_PARALLEL}
  ${_TESTS}
  ${_UTILS}
)

source_group(TREE ${CMAKE_SOURCE_DIR} FILES
  ${_AI_MCTS}
  ${_APPLICATION}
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