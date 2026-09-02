if(NOT TARGET run-password)
    add_custom_target(run-password
        COMMAND $<TARGET_FILE:connect_password>
        DEPENDS connect_password
        COMMENT "Executando connect_password"
        VERBATIM
    )
endif()

if(NOT TARGET run-sshconfig)
    add_custom_target(run-sshconfig
        COMMAND $<TARGET_FILE:connect_sshconfig>
        DEPENDS connect_sshconfig
        COMMENT "Executando connect_sshconfig"
        VERBATIM
    )
endif()
