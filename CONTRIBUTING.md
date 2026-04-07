# Contributing

Thank you for your interest in contributing.

Before contributing, please read and agree to our [Contributor License Agreement (CLA)](CLA.md).

This allows us to relicense the project under other (open-source) licenses if needed. For example, this would enable us (the [project maintainers](/MAINTAINERS.md)) to release a version under Apache 2.0 for [TinyTapeout](https://tinytapeout.com).

To indicate your agreement, please include a statement confirming your acceptance in your pull request (PR) description or comment, for example:

> I have read and hereby sign the CLA document.

## Verible formating

If you have installed the recommended extensions from the workspace, you should have the `Verilog-HDL/SystemVerilog` extension. You will also need to install Verible, available from [the project's GitHub](https://github.com/chipsalliance/verible).

The workspace is configured to automagically format your `.sv` files when saving. Should this not be desired at any point, you can save without formatting with the key combination `Ctrl + K`, followed by `S`. Unformatted code use should be minimised wherever possible.

## Verilator

Depending on the location your package manager downloads the verilator header files to, you may need to change `configurations.includePath` in [`.vscode/c_cpp_properties.json`](.vscode/c_c_cpp_properties.json). On standard Ubuntu + apt, this location is `/usr/share/verilator/include`.

## Branches

Due to the GitHub plan we have access to, we cannot protect the `main` branch from being directly pushed to. DO NOT PUSH TO `main` DIRECTLY - create a branch for your work then file a pull request and add the appropriate person as a reviewer to merge. If you have any queries about this project's GitHub structure, ask the Repo Master [Alex](https://github.com/alex-ha-192/), or for general Git queries talk to [Thomas](https://github.com/Weissnix4711) or [George](https://github.com/georgerob801).

## Commit messages

Use Conventional Commits when adding commits to your branch - press the circle next to the tick (as shown below) on the source control tab to start the commit process.

![Conventional Commits](docs/images/conventionalcommits.png)

Please note that this depends on you having installed the workspace's recommended extensions - it will not appear until you have.
