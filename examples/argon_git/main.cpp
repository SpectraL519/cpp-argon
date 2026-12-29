#include <argon/argument_parser.hpp>

int main(int argc, char* argv[]) {
    constexpr argon::format_config help_fmt{
        .base_style = {.fg = {{.r = 190, .g = 195, .b = 200}}},
        .header_style = {.fg = {{.r = 95, .g = 175, .b = 115}}, .bold = true},
        .arg_style = {.fg = {{.r = 45, .g = 135, .b = 140}}, .bold = true},
        .param_style = {.fg = {{.r = 140, .g = 155, .b = 165}}, .italic = true, .dim = true}
    };

    // top-level git parser
    argon::argument_parser git("argon-git");
    git.version("v0.1.0")
        .description("A minimal Git CLI clone built with CPP-ARGON")
        .default_arguments(argon::default_argument::o_help, argon::default_argument::o_version)
        .formatting(help_fmt);

    // subcommand: init
    auto& init =
        git.add_subparser("init")
            .default_arguments(argon::default_argument::o_help)
            .description("Create an empty Git repository or reinitialize an existing one")
            .formatting(help_fmt)
            .handler([](argon::argument_parser& p) {
                std::cout << "Initializing " << (p.is_used("bare") ? "bare " : "") << "repository.."
                          << '\n';
            });
    init.add_optional_argument<argon::none_type>("bare").help("Create a bare repository");

    // subcommand: add
    auto& add =
        git.add_subparser("add")
            .default_arguments(argon::default_argument::o_help)
            .description("Add file contents to the index")
            .formatting(help_fmt)
            .handler([](argon::argument_parser& p) {
                const auto& pathspec = p.values("pathspec");
                if (p.value<bool>("update")) {
                    std::cout << "Updating index at matching pathspec";
                    if (not pathspec.empty())
                        std::cout << " from paths: " << argon::util::join(pathspec);
                    std::cout << '\n';
                }
                else if (not pathspec.empty()) {
                    std::cout
                        << "Adding files from pathspec: " << argon::util::join(pathspec) << '\n';
                }
                else {
                    std::cout << "No pathspec specified. Nothing to add." << '\n';
                }
            });
    auto& add_pathspec_args = add.add_group("Pathspec Arguments").required();
    add.add_positional_argument(add_pathspec_args, "pathspec")
        .required(false)
        .nargs(argon::nargs::any())
        .help("Files to add");
    add.add_flag(add_pathspec_args, "update", "u")
        .help("Update the index just where it already has an entry matching <pathspec>");

    // subcommand: commit
    auto& commit =
        git.add_subparser("commit")
            .default_arguments(argon::default_argument::o_help)
            .description("Record changes to the repository")
            .formatting(help_fmt)
            .handler([](argon::argument_parser& p) {
                std::cout << "Committing";

                if (p.value<bool>("all"))
                    std::cout << " (all tracked files staged)";

                if (p.has_value("message"))
                    std::cout << " with message: \"" << p.value("message") << "\"";

                if (p.value<bool>("amend"))
                    std::cout << " (amending last commit)";

                std::cout << '\n';
            });
    commit.add_optional_argument("message", "m")
        .nargs(1)
        .help("Use the given message as the commit message");
    commit.add_flag("all", "a")
        .help("Automatically stage files that have been modified and deleted");
    commit.add_flag("amend").help("Replace the tip of the current branch by creating a new commit");

    // subcommand: status
    auto& status =
        git.add_subparser("status")
            .default_arguments(argon::default_argument::o_help)
            .description("Show the working tree status")
            .formatting(help_fmt)
            .handler([](argon::argument_parser& p) {
                if (p.value<bool>("short"))
                    std::cout << "On branch main\nM file1.cpp\n?? file2.cpp\n";
                else
                    std::cout << "On branch main\nnothing to commit, working tree clean\n";
            });
    status.add_flag("short", "s").help("Give the output in the short-format");

    // subcommand: push
    auto& push =
        git.add_subparser("push")
            .default_arguments(argon::default_argument::o_help)
            .description("Update remote refs along with associated objects")
            .formatting(help_fmt)
            .handler([](argon::argument_parser& p) {
                std::cout << "Pushing branch " << p.value("branch") << " to " << p.value("remote")
                          << '\n';
            });
    push.add_positional_argument("remote").required(false).default_values("origin").help(
        "Remote repository (e.g. origin)"
    );
    push.add_positional_argument("branch").required(false).default_values("main").help(
        "Branch to push (e.g. main)"
    );

    // Parse arguments and automatically invoke the resolved subparser's handler
    git.try_parse_args(argc, argv);

    return 0;
}
