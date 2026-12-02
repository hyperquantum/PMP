# AGENTS.md

## Project information

PMP (Party Music Player) is a multi-user client-server music player application written in C++ using Qt.

See [README.md](README.md) for general project information, features, architecture, and build instructions.

## Instructions

- Follow the existing code style, naming conventions, and architectural patterns.
- Prefer extending existing functionality over introducing alternative implementations.
- Avoid unnecessary dependencies.
- Keep changes focused on the requested task. Do not make unrelated refactoring or cleanup changes.
- Do not introduce backwards-incompatible changes to the client-server protocol without explicitly discussing them first.
- Preserve existing behaviour unless a change is explicitly required by the task. Do not silently introduce behavioural changes as part of unrelated modifications.

## Additional documentation

- [Client-server Network Communication Protocol](docs/client-server-protocol.md):
  Protocol design, versioning, and compatibility requirements.
