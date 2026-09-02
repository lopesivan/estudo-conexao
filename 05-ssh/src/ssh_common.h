#ifndef SSH_COMMON_H
#define SSH_COMMON_H

#include <libssh/libssh.h>

// Executa um comando remoto via canal SSH e imprime a saída no stdout.
// Retorna 0 em sucesso, -1 em erro.
int run_remote_command(ssh_session session, const char *command);

// Encerra a sessão com verify_host desabilitado (ambiente confiável/LAN).
// Em produção, prefira SSH_OPTIONS_KNOWNHOSTS + ssh_session_is_known_server().
void configure_insecure_host_check(ssh_session session);

#endif
