<p align="center"><img src="screenshots/logo.png" alt="SWE-agent 2026 logo" width="96"></p>
<h1 align="center">SWE-agent 2026</h1>
<p align="center">Research coding agent that fixes GitHub issues inside a Docker sandbox and saves every step as an inspectable trajectory</p>
<p align="center"><b>SWE-agent 2026 1.1.0 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-1.1.0-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_swe-agent-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

SWE-agent is the open source harness that takes a GitHub issue, drops your model into a sandboxed repository, and lets it work until it submits a patch. It comes from the same Princeton and Stanford group behind SWE-bench, so the whole thing is built for evaluation as much as for real use. On 30 December 2026 the repository at github.com/SWE-agent/SWE-agent showed 21,052 stars, 2,308 forks and 208 open issues, was last pushed on 21 December 2026, and the latest tagged release is v1.1.0 from 22 May 2025. The code is MIT licensed, the authors are John Yang, Carlos E. Jimenez, Alexander Wettig, Shunyu Yao, Karthik Narasimhan and Ofir Press, and the paper is arXiv:2405.15793.

The team's own README now says most new development goes into mini-swe-agent and recommends it for everyday work. SWE-agent still has things the small version does not: a YAML config with per-tool bundles, a full system and instance prompt template, SWE-ReX deployments on Docker, Modal, AWS Fargate or a local shell, batch runs over SWE-bench lite, verified, multilingual and multimodal, and two inspectors for reading the trajectory files that every run writes. If you are reproducing benchmark numbers or studying how a model actually uses a shell, this is the tool. If you only want an agent to fix a bug in your checkout, the README points you at the lighter one.

This page covers the Windows setup: the Python install, the keys, the first run, batch mode, the inspectors, and a short FAQ. The two screenshots below are the web inspector from the official documentation, showing the SymPy trajectories a SWE-bench lite run left behind.

## Screenshots

![SWE-agent web inspector trajectory file viewer listing SymPy .traj files with step counts and exit statuses, and a run stats panel showing exit status submitted, instance cost 0.39 dollars, 90,489 tokens sent, 589 received and 10 API calls](screenshots/swe-agent-2026-1.jpg)

![SWE-agent web inspector conversation history for a SymPy trajectory: str_replace_editor creating /testbed/reproduce_error.py with a TensorProduct script, then python reproduce_error.py failing to expand the product and returning to the shell prompt](screenshots/swe-agent-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_swe-agent-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Two commands that do the work:** `sweagent run` solves one problem statement, either from a local repo path plus a text file or straight from a GitHub issue URL. `sweagent run-batch` walks a list of instances with a progress bar and per-instance cost tracking.
- **Any model through LiteLLM:** Point --agent.model.name at claude-sonnet-4-20250514, gpt-4o, a Bedrock, Azure or OpenRouter name, or a local Ollama endpoint. Keys come from the environment or from a .env file in the working directory.
- **Sandboxed execution with SWE-ReX:** Deployments are handled by the SWE-ReX package: Docker by default, or Modal, AWS Fargate, a remote runtime, or a local shell if you accept the risk. The agent only sees the container it is given.
- **Tool bundles instead of one big prompt:** Tools live in folders under tools/ and are wired in through config.yaml. The default bundle mixes a bash tool, a registry of small Python helpers shaped by a registry variable, a file-map viewer that skips function bodies, an Anthropic-style str_replace_editor and a review-on-submit pass.
- **YAML config with hierarchical overrides:** Everything is set in a YAML file and can be overridden on the command line: --agent.model.per_instance_cost_limit, --agent.tools.bundles, --env.repo.github_url, --problem_statement.text and so on. Templates, policies and demonstrations are plain fields in the same file.
- **Default config tuned for bug fixing:** config/default.yaml asks the model to find the code, build a reproduction script, edit the source, rerun the script and consider edge cases. The tool bundle adds PAGER=cat, LESS=-R and other environment tweaks so shell output does not page the agent.
- **Trajectories for every run:** Each run writes a .traj file into trajectories/<user>/<experiment> with the full query, observations, model responses and run stats, plus a .pred and log file. These files drive the inspectors, swe-bench evaluation and demonstration replay.
- **Command line inspector:** `sweagent inspect` (short form sweagent i) opens a pager with vim-style keys: H and L switch trajectories, h and l step through actions, j and k scroll, v toggles the full view, o opens the logs and e opens a file in $EDITOR.
- **Web inspector:** `sweagent inspector` (capital I) starts a browser view of the same .traj files: a list on the left with exit status and step count, run stats such as instance cost, tokens sent and received and API calls, and the conversation history on the right. Point it at another folder with --directory.
- **SWE-bench, multilingual and multimodal:** The built-in instances config reads SWE-bench lite, verified and the full split, alongside the multilingual and multimodal datasets. Slicing and shuffling follow Python list syntax, and --evaluate=True hands results to sb-cli while the run is still going.
- **Custom tasks beyond issue fixing:** The docs cover competitive coding runs and custom problem statements, and the EnIGMA agent from the same group uses SWE-agent 0.7 for vulnerability discovery. A YAML file with your own prompts and tools is enough to repurpose it.
- **MIT, hackable, documented:** The license allows commercial and research use with attribution. The docs at swe-agent.com/latest cover installation, keys, tools, templates, deployments, demonstrations and adding a custom tool, and the package ships its own mkdocs site in the repo.

## What's new in 1.1.0

- **Two commands that do the work**
- **Any model through LiteLLM**
- **Sandboxed execution with SWE-ReX**
- **Tool bundles instead of one big prompt**

## How to install

1. Install Docker Desktop with WSL 2, then install Python 3.12 and Node.js LTS. Docker is what the default deployment uses to isolate the agent.
2. Clone the repository, `git clone https://github.com/SWE-agent/SWE-agent.git`, then create a virtual environment and run `python -m pip install --upgrade pip && pip install --editable .` at the repository root.
3. Put your key in the environment or in a .env file in the working directory: `ANTHROPIC_API_KEY=...` for Claude or `OPENAI_API_KEY=...` for OpenAI. Check the install with `sweagent --help`.
4. Try the documented first run: `sweagent run --agent.model.name=claude-sonnet-4-20250514 --agent.model.per_instance_cost_limit=2.00 --env.repo.github_url=https://github.com/SWE-agent/test-repo --problem_statement.github_url=https://github.com/SWE-agent/test-repo/issues/1`.
5. Watch the stages in the terminal: the deployment starts, tool bundles are installed into the container, the system and instance prompts go to the model, the agent loops until it calls submit, and the patch is extracted.
6. Look in trajectories/<user>/<experiment> for the .traj, .pred and log files, then run `sweagent inspect` for the pager or `sweagent inspector` for the browser view. Add `--directory <path>` to open a different folder.
7. For a batch, run `sweagent run-batch --config config/default.yaml --agent.model.name gpt-4o --agent.model.per_instance_cost_limit 2.00 --instances.type swe_bench --instances.subset lite --instances.split dev --instances.slice :3 --instances.shuffle=True`, and add `--evaluate=True` if you use sb-cli.
8. To change behaviour, copy config/default.yaml into your own file, edit the agent templates, the model, the tools bundles or the deployment type, and pass it with --config. Command line flags still win over the file.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, x64 or ARM64. macOS and Linux run the same code | Windows 11 with WSL 2 and Docker Desktop |
| Python | Python 3.11 or newer (sweagent/__init__.py refuses to import on anything older) | Python 3.12 in a virtual environment |
| Docker | The default deployment starts a container per run; Docker Desktop on Windows needs WSL 2 | Docker Desktop with enough disk for the SWE-bench images |
| Memory (RAM) | 4 GB for the agent process itself; the container and its test suite need more | 16 GB when running a batch |
| Disk Space | About 10 GB for a SWE-bench lite image set, plus trajectories and logs | SSD with 30 GB free for batch runs |
| Node.js | Only needed for the web inspector (sweagent inspector) | Node.js LTS on PATH |
| Network and keys | HTTPS to the model provider, GitHub, PyPI and Docker Hub | ANTHROPIC_API_KEY or OPENAI_API_KEY in the environment or a .env file |

## Compatibility

- Windows 10 and Windows 11, x64 and ARM64; the same package runs on macOS and Linux
- Python 3.11 or newer; the import check in sweagent/__init__.py raises on older interpreters
- Docker as the default deployment, plus Modal, AWS Fargate, remote runtimes and a local shell option through SWE-ReX 1.2.0 or later
- SWE-ReX version bounds are enforced at import: 1.2.0 minimum, 1.2.1 recommended
- Models: anything LiteLLM reaches, with the docs using Claude Sonnet 4 and GPT-4o as examples; local Ollama and LM Studio endpoints also work
- Instances: SWE-bench lite, verified and full, SWE-bench multilingual and multimodal, SWE-smith, or your own problem statements
- Inspectors: terminal pager with $EDITOR support, web inspector on Node.js
- Current release v1.1.0 (22 May 2025); repository pushed 21 December 2026; 21,052 stars and 2,308 forks on 30 December 2026
- License: MIT, Copyright (c) 2024 John Yang, Carlos E. Jimenez, Alexander Wettig, Shunyu Yao, Karthik Narasimhan, Ofir Press
- Paper and docs: arXiv:2405.15793, swe-agent.com/latest, with mkdocs sources in docs/

## FAQ

<details>
<summary>Is SWE-agent the same thing as mini-swe-agent?</summary>

No. mini-swe-agent is a separate, much smaller project by the same team, around a hundred lines of Python plus the bash tool. The SWE-agent README states that most current development goes to mini-swe-agent and recommends it for new users. SWE-agent remains the full harness with YAML config, tool bundles, batch benchmarking and two inspectors.

</details>

<details>
<summary>Does it work on Windows without Docker?</summary>

The agent process itself runs fine on Windows Python 3.11+. The default deployment needs Docker, which on Windows means Docker Desktop and WSL 2. You can switch to a remote runtime, Modal or AWS Fargate for execution instead, or use the local shell deployment at your own risk since the model then runs commands on your machine.

</details>

<details>
<summary>Which model should I use?</summary>

The tutorials use claude-sonnet-4-20250514 and gpt-4o. v1.1.0 shipped alongside SWE-agent-LM-32b, an open-weights model trained on SWE-smith trajectories that reached open-weights state of the art on SWE-bench verified. Any LiteLLM model name is accepted, so the choice mostly comes down to your budget and the per_instance_cost_limit you set.

</details>

<details>
<summary>How is the cost controlled?</summary>

Set --agent.model.per_instance_cost_limit, for example 2.00 dollars per instance. The inspector shows the actual figure for each trajectory, along with tokens sent, tokens received and API calls. In batch mode those come from the same call records, so a bad setting shows up quickly.

</details>

<details>
<summary>What is a trajectory and why would I read it?</summary>

A .traj file records everything the agent did: the problem statement, each action and observation pair, the model's replies and the exit status. Reading one is the fastest way to understand why a run failed, and the files can be turned into demonstrations for later runs. Both inspectors exist to make them readable.

</details>

<details>
<summary>Why does the web inspector need Node.js?</summary>

The web inspector is a small Node application started by sweagent inspector. The command line inspector has no extra requirements. If you skip the browser view, skip Node too.

</details>

<details>
<summary>Can I use this for security work or coding challenges?</summary>

The docs cover competitive coding and custom tasks, and the group's EnIGMA agent builds on SWE-agent 0.7 for vulnerability discovery. Note that EnIGMA targets the v0.7 branch, so switch to that tag if you want to reproduce that setup.

</details>

<details>
<summary>What changed in 1.1.0?</summary>

Released 22 May 2025. The trajectory format changed, with messages replaced by query. Several windowed tool bundles were renamed, review_on_submit was replaced by review_on_submit_m, and the windowed tools stopped appending a newline to new files. SWE-smith, multilingual and multimodal dataset support arrived, along with an option to raise max_output_tokens and a quick-stats tool.

</details>

<details>
<summary>Is there a Windows installer?</summary>

No. SWE-agent installs from source with pip inside a virtual environment. There is a Codespaces button in the README if you would rather try it in a browser first, and the docs describe container setups for CI.

</details>

<details>
<summary>Where can I download SWE-agent 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the SWE-agent 2026 1.1.0 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: swe agent 2026 free download, swe agent 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_swe-agent-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2026 John Yang, Carlos E. Jimenez, Alexander Wettig, Shunyu Yao, Karthik Narasimhan, Ofir Press.
