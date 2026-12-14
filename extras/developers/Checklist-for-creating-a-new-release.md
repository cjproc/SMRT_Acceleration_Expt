# Checklist for creating a new release

Before creating a release:

- Update the source code and merge it as usual.
- Go through the contribution checklists.


## Major.minor releases

To create the release:

- Create a branch called `release-x.y.0` off `master` (double check the version in properties.)
- Increment the version to `x.y.0` in the (properties)[/library.properties] file.
- Commit with `git commit -m "Update Library version to x.y.0"`.
- Push with `git push origin`.
- Create a Pull Request for the release branch in GitHub.
- Perform any necessary changes
- Create a new empty commit with message "Release x.y.z" (use --allow-empty)
- Tag the commit with `git tag x.y.0`
- Push the tag with `git push origin x.y.z` (verify with `git ls-remote --tags origin`)
- Go to [New Releases](https://github.com/cjproc/SMRT_Acceleration_Expt/releases/new)
- Create a release with the following:
  - Tag: x.y.z (Existing tag)
  - Release title: `Release x.y.0`
  - Release notes: Anything suitable
- Click **Publish release**
- It should be picked up by Actions, and by the Arduino Library Manager service.
- Pay attention to the logs if there are any failures - this can take an hour or more to propagate.


## Bugfixes

| Note: We don't close release branches, only close the PR. This is to manage bugfixes on top of a major.minor release

Bugfixes are handled manually but the process should generally work like this:

- Checkout the release branch - this may be at some point back in history and should not be rebased onto master
- Make the bugfixes to the release branch
- Confirm that the bug also affects the master branch - it may have been fixed incidentally
- Create a new branch `bugfix-x.y.z` off master
- Create a PR called `Bugfix x.y.z`
- Cherry pick the commits with `git cherry-pick START_COMMIT END_COMMIT`
- From the bugfix branch manually merge the branch with master `git merge master`
- Fix any conflicts that occur with master
- Merge the PR and delete the branch

