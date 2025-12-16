cmake_minimum_required(VERSION 4.0)
project(Commands)

set(CMAKE_CXX_STANDARD 20)

add_library(Commands)
target_sources(Commands
        PUBLIC ArgOptions.h AbstractCommandArg.h ConcreteCommandArg.h TypeUtilities.h ActionResults.h CommandArgsProvider.h CommandStructure.h Command.h ConcreteCommandArg.h CommandPool.h
        PRIVATE StringUtilities.h StringUtilities.cpp AbstractCommandArg.cpp ActionResults.cpp CommandArgsProvider.cpp CommandStructure.cpp Command.cpp CommandBuilder.cpp CommandPool.cpp
)
