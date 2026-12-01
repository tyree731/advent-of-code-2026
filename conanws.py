from conan import Workspace

class MyWorkspace(Workspace):
   """
   Minimal Workspace class definition.
   More info: https://docs.conan.io/2/incubating.html#workspaces
   """
   def name(self):
      return "advent-of-code-2026"
