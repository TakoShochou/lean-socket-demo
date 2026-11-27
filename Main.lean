import LeanSocket.Logger
import LeanSocket.Server

def main : IO Unit := do
  let log := @StderrLogger.instLoggerMIO .debug
  log.debug "debug"
  log.info "backend started..."

  registerShutdownHandler

  -- TODO type safe resource location
  -- TODO registerMiddleware
  -- TODO registerRoute

  keepAccepting_old log 0 |>.tryCatch $
     λ e => log.error (e.toString)
  log.info "backend stopped..."

/-
 -for SCGI, we don't need to get, bind, and listen socket.
  accepting connection is enough.

  let cgiSocket <- IO.getEnv "FASTCGI_SOCKET"
  when cgiSocket.isNone $ do
    throw $ IO.Error.otherError 0 "failed to find scgi socket"

  let mut shouldShutdown : IO.Ref Bool <- IO.mkRef false
  -- TODO call sigaction for SIGINT, SIGTERM event handler by FFI

  let socket : UInt32 ← getUnixSocket (cgiSocket.getD "")
    |>.tryCatch λ err => do
      IO.eprintln s!"feiled to get unix socket: {err}"
      return 0

  listenSocket socket
    |>.tryCatch λ err => do
      closeFileDescriptor socket
      IO.eprintln s!"failed to listen socket: {err}"
      return ()

  IO.eprintln "the server starts listening"
  IO.eprintln "to shutdown the server, press Ctrl + C"
  keepAccepting socket shouldShutdown
    |>.tryCatch λ err => do
    IO.eprintln s!"failed to keep listening: {err}"
    pure ()

  shutdown socket
  IO.eprintln "the server has been shutted down"
-/
