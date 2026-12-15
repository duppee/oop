#include "ConsoleSession.h"
#include "FileVisualization.h"
#include <iostream>
#include <string>

int main(int argc, char **argv) {
  if (argc > 1 && (argc > 3 || std::string(argv[1]) != "--visual-config")) {
    ConsoleView::display_visualization_usage();
    return 1;
  }

  FileVisualization visualization;
  bool use_file_visualization = false;
  if (argc > 1) {
    const std::string filename =
        argc == 3 ? argv[2] : "config/visualization.txt";
    use_file_visualization = visualization.load(filename);
    if (!use_file_visualization) {
      ConsoleView::display_visualization_warning(filename);
    }
  }

  const std::string controls_file = "config/controls.txt";
  KeyBindings bindings;
  ConsoleView view(bindings);
  if (!bindings.load(controls_file)) {
    view.display_controls_warning(controls_file);
  }
  ConsoleInput input(std::cin, bindings);
  if (use_file_visualization) {
    ConsoleSession<FileVisualization>(input, view, visualization).run_menu();
  } else {
    ConsoleSession<>(input, view).run_menu();
  }
  return 0;
}
