// Exemplo 2: usa o alias "dev" já configurado em ~/.ssh/config
// (Host dev / HostName 192.168.2.43 / User ivan / IdentityFile ...).
// Cria test.txt com a hora da conexão e desconecta.

#include "ssh_common.h"

#include <cstdio>
#include <cstdlib>

int main()
{
    const char *host_alias = "dev"; // resolvido via ~/.ssh/config

    ssh_session session = ssh_new();
    if (session == NULL)
    {
        fprintf(stderr, "Erro ao criar sessão SSH\n");
        return EXIT_FAILURE;
    }

    ssh_options_set(session, SSH_OPTIONS_HOST, host_alias);

    // Carrega ~/.ssh/config para resolver Port, User, IdentityFile, etc.
    int rc = ssh_options_parse_config(session, NULL);
    if (rc != 0)
    {
        fprintf(stderr, "Erro ao ler ~/.ssh/config\n");
        ssh_free(session);
        return EXIT_FAILURE;
    }

    configure_insecure_host_check(session);

    rc = ssh_connect(session);
    if (rc != SSH_OK)
    {
        fprintf(stderr, "Erro ao conectar em '%s': %s\n", host_alias, ssh_get_error(session));
        ssh_free(session);
        return EXIT_FAILURE;
    }

    // Autenticação via chave pública (IdentityFile do ~/.ssh/config,
    // ou agente SSH se disponível).
    rc = ssh_userauth_publickey_auto(session, NULL, NULL);
    if (rc != SSH_AUTH_SUCCESS)
    {
        fprintf(stderr, "Erro de autenticação por chave: %s\n", ssh_get_error(session));
        ssh_disconnect(session);
        ssh_free(session);
        return EXIT_FAILURE;
    }

    printf("Conectado em '%s'\n", host_alias);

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
