function(embed_shader TARGET SHADER_FILE VAR_NAME OUTPUT_HPP)
	set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SHADER_FILE}")
	
	file(READ "${SHADER_FILE}" SHADER_CONTENT)
	set(SHADER_VAR_NAME "${VAR_NAME}")
	
	set(FULL_OUTPUT_PATH "${CMAKE_CURRENT_BINARY_DIR}/generated/private/default-shaders/${OUTPUT_HPP}")
	configure_file(
		"${CMAKE_CURRENT_SOURCE_DIR}/cmake/shader_template.hpp.in"
		"${FULL_OUTPUT_PATH}"
		@ONLY
	)
endfunction()