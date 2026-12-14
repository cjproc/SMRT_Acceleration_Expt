# Checklist for creating a new release

Before creating a release:

- Update the source code and merge it normally.
- Go through the contribution checklists.


To create the release:

- Create a branch called `release-x.y.z` off `master` (double check the version in properties.)
- Increment the version to `x.y.z` in the (properties)[/library.properties] file.
- Commit with `git commit -m "Update Library version to x.y.z"`.
- Push with `git push origin`.
- Create a Pull Request for the release branch in GitHub.
- Perform any necessary changes
- Create a new empty commit with message "Release x.y.z" (use --allow-empty)
- Tag the commit with `git tag x.y.z`
- Push the tag with `git push origin x.y.z` (verify with `git ls-remote --tags origin`)
- Go to [New Releases](https://github.com/cjproc/SMRT_Acceleration_Expt/releases/new)
- Create a release with the following:
  - Tag: x.y.z (Existing tag)
  - Release title: "Release x.y.z"
  - Release notes: Anything suitable
- Click **Publish release**
- It should be picked up by Actions, and by the Arduino Library Manager service.
- Pay attention to the logs if there are any failures - this can take an hour or more to propagate.

| Note: We don't close release branches, only close the PR. This is to manage bugfixes on top of a major.minor release
