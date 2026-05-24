cmake_minimum_required(VERSION 3.25)

project(lab3bdop LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()


add_library(hashTable_lib ${BUILD_TYPE_LIBS}
	include/hashTable.h
	include/hashTable.c
)

add_library(utilities_lib ${BUILD_TYPE_LIBS}
	include/utilities.h
	include/utilities.c
)

add_executable(lab3bdop src/main.c src/manager.c)

target_link_libraries(lab3bdop
	PRIVATE hashTable_lib
	PRIVATE utilities_lib
	PUBLIC m
)

