cmake_minimum_required(VERSION 3.20)
project(tbcpp_review CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# 이 폴더 아래의 모든 blank.cpp / answer.cpp 를 자동으로 찾아
# 각각 별도의 실행 파일(타겟)로 등록한다.
# 새 실습(챕터/문제)이 추가되어도 이 파일은 수정할 필요가 없다.
file(GLOB_RECURSE REVIEW_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

foreach(src ${REVIEW_SOURCES})
  get_filename_component(src_dir "${src}" DIRECTORY)
  get_filename_component(src_name "${src}" NAME_WE) # blank | answer
  get_filename_component(exercise_dir_name "${src_dir}" NAME)
  get_filename_component(chapter_dir "${src_dir}" DIRECTORY)
  get_filename_component(chapter_dir_name "${chapter_dir}" NAME)

  string(REGEX MATCH "^chapter([0-9]+)" _chapter_match "${chapter_dir_name}")
  if("${_chapter_match}" STREQUAL "")
    continue()
  endif()
  set(chapter_num "${CMAKE_MATCH_1}")

  string(REGEX MATCH "^([0-9]+)" _exercise_match "${exercise_dir_name}")
  if("${_exercise_match}" STREQUAL "")
    continue()
  endif()
  set(exercise_num "${CMAKE_MATCH_1}")

  set(target_name "ch${chapter_num}_${exercise_num}_${src_name}")

  add_executable(${target_name} "${src}")
  target_include_directories(${target_name} PRIVATE "${src_dir}")
  target_link_libraries(${target_name} PRIVATE Threads::Threads)
  set_target_properties(${target_name} PROPERTIES FOLDER "${chapter_dir_name}")
endforeach()
