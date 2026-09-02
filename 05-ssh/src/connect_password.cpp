// Exemplo 1: conecta em 192.168.2.43 com usuário/senha,
// cria test.txt com a hora da conexão e desconecta.

#include "ssh_common.h"

#include <cstdio>
#include <cstdlib>

int main()
{
    const char *host     = "192.168.2.43";
    const char *user     = "ivan";
    const char *password = "verde20";

    ssh_session session = ssh_new();
    if (session == NULL)
    {
        fprintf(stderr, "Erro ao criar sessão SSH\n");
        return EXIT_FAILURE;
    }

    ssh_options_set(session, SSH_OPTIONS_HOST, host);
    ssh_options_set(session, SSH_OPTIONS_USER, user);
    configure_insecure_host_check(session);

    int rc = ssh_connect(session);
    if (rc != SSH_OK)
    {
        fprintf(stderr, "Erro ao conectar em %s: %s\n", host, ssh_get_error(session));
        ssh_free(session);
        return EXIT_FAILURE;
    }

    rc = ssh_userauth_password(session, NULL, password);
    if (rc != SSH_AUTH_SUCCESS)
    {
        fprintf(stderr, "Erro de autenticação: %s\n", ssh_get_error(session));
        ssh_disconnect(session);
        ssh_free(session);
        return EXIT_FAILURE;
    }

    printf("Conectado em %s como %s\n", host, user);

    const char *command = "echo \"Conexao em: $(date '+%Y-%m-%d %H:%M:%S')\" > ~/test.txt";
    if (run_remote_command(session, command) != 0)
    {
        ssh_disconnect(session);
        ssh_free(session);
        return EXIT_FAILURE;
    }

    printf("test.txt criado no host remoto.\n");

    ssh_disconnect(session);
    ssh_free(session);

    printf("Desconectado.\n");

    return EXIT_SUCCESS;
}
