find_path(OGL33_INCLUDE_DIR 
	NAMES glad/ogl33.h
	PATHS
		${CMAKE_INCLUDE_PATH}
		${CMAKE_CURRENT_LIST_DIR}/../../deps/glad/include
	REQUIRED
)

mark_as_advanced(OGL33_INCLUDE_DIR)