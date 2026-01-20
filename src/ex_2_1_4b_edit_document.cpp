#include <thread>
#include <vector>
#include "common.hpp"

// This is a non-GUI simulation of the book's "edit_document" example.
// We model user commands as a fixed sequence so you can run it non-interactively.

enum command_type { open_new_document, edit, quit };

struct user_command {
    command_type type;
    std::string payload;
};

static void open_document_and_display_gui(const std::string& filename)
{
    log_line("ui", "open_document: " + filename);
}

static void process_user_input(const user_command& cmd)
{
    if (cmd.type == edit) {
        log_line("ui", "edit: " + cmd.payload);
        short_sleep_ms(80);
    }
}

static void edit_document(const std::string& filename, std::vector<user_command> script)
{
    open_document_and_display_gui(filename);

    for (const auto& cmd : script) {
        if (cmd.type == open_new_document) {
            const std::string new_name = cmd.payload;

            // Start a new thread running the same function for the new document.
            // In this demo, the new document has a tiny script.
            std::vector<user_command> child_script {
                { edit, "child edit 1" },
                { edit, "child edit 2" },
                { quit, "" },
            };

            std::thread t(edit_document, new_name, child_script);
            t.detach();
            log_line("ui", "detached editor thread for: " + new_name);
        } else if (cmd.type == quit) {
            log_line("ui", "quit: " + filename);
            return;
        } else {
            process_user_input(cmd);
        }
    }
}

int main()
{
    log_line("main", "start");

    std::vector<user_command> script {
        { edit, "type something" },
        { open_new_document, "doc_B.txt" },
        { edit, "more edits" },
        { quit, "" },
    };

    edit_document("doc_A.txt", script);

    // Give detached child thread time to finish for demo purposes.
    short_sleep_ms(800);
    log_line("main", "done");
}
