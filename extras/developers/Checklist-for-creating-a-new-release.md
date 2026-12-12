# Checklist for creating a new release

- Update the source code merge it normally.
- Go through the contribution checklists.
- Create a new release branch off of `master` called `release-x.y.z` (double check the version in properties.)
- Increment the version to `x.y.z` in the (properties)[/library.properties] file.
  - This library follows semantic versioning (`x` - major/breaking, `y` - minor/new feature, `z` - bug fix/same API)
- Commit with `git commit -m "Release x.y.z"`.
- Push with `git push origin`.
- Tag the current commit with `git tag x.y.z`
- Push the tag with `git push origin x.y.z`A (verify with `git ls-remote --tags origin`)
- Create a Pull Request for the release branch in GitHub.
- Go to [New Releases](https://github.com/cjproc/SMRT_Acceleration_Expt/releases/new)
- Create a release with the following:
  - Tag: x.y.z (Existing tag)
  - Release title: "Release x.y.z"
  - Release notes: Anything suitable
- Click **Publish release**
- Check for updates on [Arduino Libraries](https://docs.arduino.cc/libraries/smrt_acceleration_expt/) (the release manager checks every hour)
