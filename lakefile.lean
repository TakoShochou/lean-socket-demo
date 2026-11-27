import Lake
open Lake DSL

package «lean-socket» where
  version := v!"0.1.0"
  moreLeancArgs := #["-g", "-O0"]

lean_lib «LeanSocket» where
  -- add library configuration options here

@[default_target]
lean_exe «lean-socket» where
  root := `Main
  moreLinkArgs := #["-L", s!"{__dir__}/.lake/build/lib", "-lnative"]
  -- supportInterpreter := true

target «server.o» (pkg : NPackage _package.name) : System.FilePath := do
  let outFile := pkg.buildDir / "out" / "server.o"
  let source ← inputFile (pkg.dir / "native" / "server.c") true
  let built ← buildFileAfterDep outFile source λ srcFile => do
    let flags :=
      #["-I", (← getLeanIncludeDir).toString , "-Wall",  "-Werror", "-fPIC", "-g", "-O2", "-std=c17"]
    compileO outFile srcFile flags "clang"
  return built

target «request.o» (pkg: NPackage _package.name) : System.FilePath := do
  let outFile := pkg.buildDir / "out" / "request.o"
  let source ← inputFile (pkg.dir / "native" / "request1.c") true -- TODO change path if needed
  let built ← buildFileAfterDep outFile source λ srcFile => do
    let flags :=
      #["-I", (← getLeanIncludeDir).toString , "-Wall",  "-Werror", "-fPIC", "-g", "-O2", "-std=c17"]
    compileO outFile srcFile flags "clang"
  return built

target «lean_helper.o» (pkg: NPackage _package.name) : System.FilePath := do
  let outFile := pkg.buildDir / "out" / "lean_helper.o"
  let source ← inputFile (pkg.dir / "native" / "lean_helper.c") true
  let built ← buildFileAfterDep outFile source λ srcFile => do
    let flags :=
     #["-I", (← getLeanIncludeDir).toString , "-Wall",  "-Werror", "-fPIC", "-g", "-O2", "-std=c17"]
    compileO outFile srcFile flags "clang"
  return built

target «posix.o» (pkg : NPackage _package.name) : System.FilePath := do
  let outFile := pkg.buildDir / "out" / "posix.o"
  let source ← inputFile (pkg.dir / "native" / "posix.c") true
  let built ← buildFileAfterDep outFile source λ srcFile => do
    let flags :=
      #["-I", (← getLeanIncludeDir).toString , "-Wall",  "-Werror", "-fPIC", "-g", "-O2", "-std=c17"]
    compileO outFile srcFile flags "clang"
  return built

extern_lib «native» (pkg : NPackage _package.name) := do
  let name := nameToStaticLib "native"
  let serverBuildInfo : BuildInfo := pkg.target `«server.o»
  --^ guillemets are required for lake to resolve buildInfo type when fetch'd
  let serverJob : Job System.FilePath <- serverBuildInfo.fetch
  let requestBuildInfo : BuildInfo := pkg.target `«request.o»
  let requestJob : Job System.FilePath <- requestBuildInfo.fetch
  let leanHelperBuildInfo : BuildInfo := pkg.target `«lean_helper.o»
  let leanHelperJob : Job System.FilePath <- leanHelperBuildInfo.fetch
  let posixBuildInfo : BuildInfo := pkg.target `«posix.o»
  let posixJob : Job System.FilePath ← posixBuildInfo.fetch
  buildStaticLib
    (pkg.buildDir / "lib" / name)
    #[serverJob, requestJob, leanHelperJob, posixJob]
