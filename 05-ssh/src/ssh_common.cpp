#include "ssh_common.h"

#include <cstdio>
#include <cstring>

int run_remote_command(ssh_session session, const char *command)
{
    ssh_channel channel = ssh_channel_new(session);
    if (channel == NULL)
    {
        fprintf(stderr, "Erro ao criar canal: %s\n", ssh_get_error(session));
        return -1;
    }

    int rc = ssh_channel_open_session(channel);
    if (rc != SSH_OK)
    {
        fprintf(stderr, "Erro ao abrir canal: %s\n", ssh_get_error(session));
        ssh_channel_free(channel);
        return -1;
    }

    rc = ssh_channel_request_exec(channel, command);
    if (rc != SSH_OK)
    {
        fprintf(stderr, "Erro ao executar comando: %s\n", ssh_get_error(session));
        ssh_channel_close(channel);
        ssh_channel_free(channel);
        return -1;
    }

    char buffer[256];
    int nbytes = ssh_channel_read(channel, buffer, sizeof(buffer), 0);
    while (nbytes > 0)
    {
        fwrite(buffer, 1, static_cast<size_t>(nbytes), stdout);
        nbytes = ssh_channel_read(channel, buffer, sizeof(buffer), 0);
    }

    ssh_channel_send_eof(channel);
    ssh_channel_close(channel);
    ssh_channel_free(channel);

    return 0;
}

void configure_insecure_host_check(ssh_session session)
{
    // ATENÇÃO: desabilita a verificação de host conhecido.
    // Use apenas em rede local/confiável (192.168.x.x).
    int verbosity = SSH_LOG_NOLOG;
    ssh_options_set(session, SSH_OPTIONS_LOG_VERBOSITY, &verbosity);
}
