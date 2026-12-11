# Repository scripts

These scripts are designed to be run from the root of the repository to aid the development process. Theoretically there could be a script for every action taken, so only scripts which will provide value to everyone should really go here. They should:

- perform highly repetetive actions (e.g. run-on-change)
- provide the correct configurations and arguments automatically; if a script fails, you know something is wrong with your setup - and hopefully how


## Running the scripts

You can run them manually by passing the path i.e. `bin/sm.run $SKETCH`, but also provided is a `.envrc` file which is read by `direnv` ([docs](https://direnv.net/).) This sets up your path and creates environment variables - you should be able to run `sm.run` from anywhere in the repository.

Note that some scripts use tools which are not necessarily available on all systems - please review them and install anything you are missing.
