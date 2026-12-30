#include "./help_command.h"
#include "../command.h"
#include "version.h"
#include <stdio.h>

#ifdef __linux__
#include <limits.h>
#include <unistd.h>
#endif

static const char usage[] =
    "Usage: cross_class_cli [command]\n"
    "       cross_class_cli <transpiler> <input-file> <output-file>";

static const char commands[] =
    "Commands:\n"
    "  -h, --help         Show this help (also shown with no arguments).\n"
    "  -v, --version      Print the CrossClass version.\n"
    "  list-transpilers   List the available transpilers and their names.\n"
    "  <transpiler> <input-file> <output-file>\n"
    "                     Transpile a class definition to the output file.";

static void print_executable(const char *invocation) {
#ifdef __linux__
  // argv[0] can be just a name when the shell finds us on PATH.
  char path[PATH_MAX];
  ssize_t length = readlink("/proc/self/exe", path, sizeof(path));
  if (length > 0 && (size_t)length < sizeof(path)) {
    path[length] = '\0';
    printf("Executable: %s\n", path);
    return;
  }
#endif
  printf("Executable: %s\n", invocation);
}

struct Command_Result help_command(int argc, char **argv) {
  struct Version version = get_current_version();
  printf("CrossClass %d.%d.%d\n", version.major, version.minor, version.patch);
  print_executable(argc > 0 && argv[0][0] ? argv[0] : "cross_class_cli");
  printf("\n%s\n\n%s\n", usage, commands);

  struct Command_Result result = {.status = COMMAND_RESULT_SUCCESS,
                                  .message = "Ok"};

  return result;
}
