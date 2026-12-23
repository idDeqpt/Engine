function(generate_example_script TARGET)
	set(TARGET_NAME ${TARGET})
	set(RUNTIME_DIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

	if(WIN32)
		file(GENERATE
			OUTPUT "${CMAKE_SOURCE_DIR}/examples/${TARGET_NAME}/Execute_${BUILD_TYPE_LABEL}_$<CONFIG>.bat"
			CONTENT "start \"${TARGET_NAME}\" \"${RUNTIME_DIR}\\${TARGET_NAME}.exe\"\n"
		)
	endif()
endfunction()