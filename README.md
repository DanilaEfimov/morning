# morning

A modular system for building projects from user requests. Independent tools prepare the required files, and a deterministic builder produces the final result. HTML is the first target format, not a limitation of the design.

The project is under development. The command-line interface and manifest formats described below are design notes; they are not all implemented yet.

## How it works

The user starts a run through the `morning` command. The orchestrator reads a workflow manifest, validates it, builds a directed acyclic graph (DAG), and schedules its tasks. Independent tools can run in parallel. Their files and execution manifests are stored in the workspace and passed to downstream tools according to the workflow.

A required Memory Agent reads the user's preferences from `vibe.ini` and maintains the long-term preference memory. The memory can gradually acquire new themes and comments between runs. Its growth is controlled by a setting in `settings.json`.

A builder is a tool with a terminal role in the DAG. It consumes prepared artifacts and build options, then produces the final output. A workflow may have more than one terminal builder.

## Components

- **Orchestrator** reads the workflow, validates dependencies, detects cycles, determines the execution order, and runs ready tasks.
- **Memory Agent** reads and updates the user's persistent preferences. It is the required agent in every `morning` installation.
- **Tools** are independent programs that produce artifacts. A tool may use an AI model, an external API, or a deterministic implementation. Tools do not call or refer to one another directly.
- **Builders** are tools that produce final artifacts and have no downstream consumers in the workflow.
- **SDKs** provide language-specific helpers for implementing the common tool protocol. C++ and Python are the initial targets; Java may be considered later.
- **CLI** provides one public entry point for users. Internal components can remain separate programs or modules.

## Manifests

The design uses three distinct manifests:

- **Tool Manifest** describes one tool: its identity, version, accepted input, and the kinds of artifacts it can produce. It does not name specific consumers of those artifacts.
- **Workflow Manifest** describes one pipeline: the tools to run, their dependencies, artifact connections, and the terminal builder or builders. The orchestrator builds the DAG from this file.
- **Execution Manifest** is written by a tool after a run. It reports the execution status and lists the artifacts it created, including their paths and types.

This separation keeps tools independent. A tool describes its own capabilities; the workflow describes how tools are connected.

The orchestrator's graph analysis is intended to stay small and practical: validate references, detect cycles, determine a topological execution order, and schedule independent tasks. The project does not aim to provide a general-purpose workflow optimizer.

## User preferences

The user-editable configuration is stored separately from generated projects:

```text
~/.config/morning/
├── vibe.ini
└── settings.json
```

Example `vibe.ini`:

```ini
[vibe]
themes = ponies, anime, yuri
style = colorful, dreamy
comments = playful, a little nostalgic
```

Example `settings.json`:

```json
{
  "growth": 0.25
}
```

`growth` is a value from `0` to `1` that controls how actively the Memory Agent may evolve the stored preferences. The exact update policy belongs to the Memory Agent implementation.

## Command-line interface

Users interact with the system through `morning`. The intended command shape is illustrated below; command names and options may change during development.

```bash
# Run a workflow
morning run -i ./input

# Inspect and edit preferences
morning vibe show
morning vibe add theme=pony
morning vibe remove theme=anime

# Discover tools and builders
morning tools list
morning tools rescan
morning builders list
morning builders rescan
```

The CLI is the public interface; it does not require users to invoke the orchestrator or the Memory Agent directly.

## Developing tools and builders

A tool receives a text or JSON input, works in its assigned workspace, writes its artifacts, and returns an execution manifest. It must follow the common protocol, but it does not have to use a particular programming language or AI model.

A builder follows the same tool contract. Its role is declared in the workflow, where it is used as a terminal node. The builder should be deterministic: given the same inputs and options, it should produce the same output.

The planned C++ and Python SDKs will provide helpers for input handling, workspace and artifact access, and execution-manifest generation. A tool can also implement the protocol directly without using an SDK.

## Output

Each run gets its own output directory so that earlier results are not overwritten. A run may contain tool manifests, intermediate artifacts, and one or more final builder outputs.

```text
morning-output/
└── run-<timestamp>/
    ├── manifests/
    ├── assets/
    └── output/
```

The exact directory layout is part of the implementation and may evolve.

## Development status

`morning` is at an early design and implementation stage. The architecture is being developed around a shared tool protocol, manifest-driven workflows, and a deterministic build step. Installation and build instructions will be added when the executable targets and CLI are in place.
