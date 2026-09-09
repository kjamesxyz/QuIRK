# GitFlow

This serves as a guide on how to use the core branches of this repository. 

## main

This is the product. ONLY STABLE CODE is allowed here.

## devel

This is the active work zone for development. All new features are merged here and tested before moving to main. 

### features

This branch is exclusively used to add new features to the software. When a new feature is completed, it is merged into `devel`

### release 

This is where the next iteration of main is stitched together. Once the `devel` branch has reached a stable state, it is moved here where installation & isolated building can be tested. Once complete, this is merged into `main`. 

### hotfix 

This will not be used until after full release. This will be forked from `main` and then merged right back into `main` in the event a hotfix is needed. 
