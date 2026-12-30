#include "./commands/command.h"
#include "./commands/command_list.h"

int main(int argc, char *argv[]) {
  int skip = argc > 0 ? 1 : 0;
  struct Command_Data *command = parse_command(argc - skip, argv + skip);

  // Help also needs the program name. Other handlers expect just the arguments.
  if (command->type != VC_HELP) {
    argc -= skip;
    argv += skip;
  }
  struct Command_Result result = command->command_function(argc, argv);

  return result.status;
}
