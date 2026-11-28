# fm-1

## Base install before development

```sh
    # Setup.
git init  
git branch -m main  

    # Add your remote.
git remote add origin git@github.com:pelevesque/fm-1.git  

    # Initial commit.
git commit --allow-empty -m "Initial commit"  

    # Add fm1-base with felluca-bsp.  
git submodule add https://github.com/charlesvestal/fm1-base base  
git submodule update --init --recursive  
git commit -m "Add fm1-base with felluca-bsp"  
  
    # Add app scaffolding.  
cp -r base/template app  
git commit -m "Add app scaffolding"  
```

## Build

```sh  
    # Dependency.
brew install emscripten  

    # Build the emulator.  
cd ~/fm-1/base && python3 tools/build.py ../app --web  

    # Serve it and open it.  
cd ~/fm-1/app/build/emu && python3 -m http.server 8000  
```
