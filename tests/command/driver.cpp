#include <crails/cli/command.hpp>
#include <crails/cli/command_index.hpp>
#include <crails/cli/process.hpp>

#undef NDEBUG
#include <cassert>

struct TestCommand : public Crails::Command
{
  int run() override { return options.count("name") ? options["name"].as<std::string>().length() : 0; }
  void options_description(boost::program_options::options_description& desc) const override
  {
    desc.add_options()
      ("name,n", boost::program_options::value<std::string>(), "test name");
  }
};

int main()
{
  // Crails::Command
  {
    TestCommand command;
    const char* argv[] = {"driver", "-n", "1234"};

    command.initialize(3, argv);
    assert(command.run() == 4);
  }

  // Crails::CommandIndex success
  {
    Crails::CommandIndex index;
    const char* argv[] = {"driver", "test", "--name", "12345"};

    index.add_command("test", []() { return std::make_shared<TestCommand>(); });
    assert(index.initialize(4, argv) == true);
    assert(index.run() == 5);
  }

  // Crails::CommandIndex not found
  {
    Crails::CommandIndex index;
    const char* argv[] = {"driver", "test", "--name", "12345"};

    index.add_command("test2", []() { return std::make_shared<TestCommand>(); });
    assert(index.initialize(4, argv) == false);
  }

#ifndef _WIN32
  // Crails::ExecutableCommand input
  {
    Crails::ExecutableCommand command;
    std::string output;

    command.path = "cat";
    command.input = "secret\n";
    assert(Crails::run_command(command, output) && output == "secret\n");

    // more than a pipe holds, in both directions at once
    command.input = std::string(4 * 1024 * 1024, 'x');
    assert(Crails::run_command(command, output) && output == *command.input);

    // a command which does not read its input
    command.path = "true";
    assert(Crails::run_command(command, output));
    assert(Crails::run_command(command));

    // without capture
    command.path = "grep";
    command << "-q" << "secret";
    command.input = "secret\n";
    assert(Crails::run_command(command));
    command.input = "";
    assert(!Crails::run_command(command));
  }
#endif

  return 0;
}
