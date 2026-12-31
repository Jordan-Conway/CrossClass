#include "./commands/command.h"
#include "./commands/command_list.h"

int main(int argc, char *argv[]) {
  // parse_command matches user arguments, not the executable name.
  // With argc == 0 there is no name to skip.
  int skip = argc > 0 ? 1 : 0;
  struct Command_Data *command = parse_command(argc - skip, argv + skip);

  struct Command_Result result = command->command_function(argc, argv);

  return result.status;
}
