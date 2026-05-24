cmake_minimum_required(VERSION 3.25)

project(lab5 LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()

include_directories("/usr/include/graphviz/")

add_library(utilities_lib ${BUILD_TYPE_LIBS}
	include/utilities/utilities.h
	include/utilities/utilitiesInput.c
	include/utilities/utilitiesList.c
	include/utilities/utilitiesStack.c
	include/utilities/utilitiesQueueWithPriority.c
)

add_library(graph_lib ${BUILD_TYPE_LIBS}
	include/graph.h
	include/graph.c
	include/graphOther.c
	include/graphRender.c
	include/graphSpecial.c
)

add_executable(lab5 src/main.c src/manager.c)

target_link_libraries(lab5
	PRIVATE utilities_lib
	PRIVATE graph_lib
	PRIVATE cgraph gvc
)
