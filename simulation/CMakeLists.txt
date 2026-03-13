cmake_minimum_required(VERSION 3.16)
project(BeamAcousticGeant4Root LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT Geant4_DIR AND DEFINED ENV{GEANT4_DIR})
  set(Geant4_DIR $ENV{GEANT4_DIR})
endif()

find_package(Geant4 REQUIRED)
find_package(ROOT REQUIRED COMPONENTS Core RIO Tree Hist Graf Gpad)

include(${Geant4_USE_FILE})
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${ROOT_INCLUDE_DIRS})

set(SOURCES
  beam_sim.cc
  src/DetectorConstruction.cc
  src/PhysicsList.cc
  src/PrimaryGeneratorAction.cc
  src/RunAction.cc
  src/EventAction.cc
  src/SteppingAction.cc
  src/ActionInitialization.cc
)

add_executable(beam_sim ${SOURCES})
target_link_libraries(beam_sim PRIVATE
  Geant4::G4run
  Geant4::G4interfaces
  Geant4::G4physicslists
  ROOT::Core
  ROOT::RIO
  ROOT::Tree
  ROOT::Hist
  ROOT::Graf
  ROOT::Gpad
)

file(COPY ${PROJECT_SOURCE_DIR}/macros DESTINATION ${PROJECT_BINARY_DIR})
file(COPY ${PROJECT_SOURCE_DIR}/analysis DESTINATION ${PROJECT_BINARY_DIR})
