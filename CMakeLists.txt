cmake_minimum_required (VERSION 3.10)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("CurvesTestTask")

add_library(curvesLib STATIC curvesLib.cpp)

# Добавьте источник в исполняемый файл этого проекта.
add_executable (CurvesTestTask "CurvesTestTask.cpp")

set_property(TARGET CurvesTestTask PROPERTY CXX_STANDARD 17)

target_link_libraries(CurvesTestTask curvesLib)

target_include_directories( curvesLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories( CurvesTestTask PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

