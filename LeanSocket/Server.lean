import LeanSocket.FFI
import LeanSocket.Util
import LeanSocket.Logger

partial def keepAccepting (socket : UInt32) : IO Unit := do
  when (<- getShouldShutdownFlag) $ do
    throw $ IO.Error.otherError 0 "shutdown signal has been triggered"

  let conn : UInt32 <- acceptSocket socket
    |>.tryCatch λ err => do
      throw $ IO.Error.otherError 0 s!"failed to accept connection: {err}"

  dbg_trace "[CONNECTION]"
  pure ()



partial def keepAccepting_old (log : Logger.LoggerM IO Λ) (socket : UInt32) : IO Unit := do
  when (<- getShouldShutdownFlag) $ do
    throw $ IO.Error.otherError 0 "shutdown signal has been triggered"

  let conn <- acceptSocket socket
    |>.tryCatch λ err => do
      throw $ IO.Error.otherError 0 s!"failed to accept connection: {err}"

  log.info "[proc=123] [req=123456] [path=/foo/bar] [user=foo@example.com] [ip=0.0.0.0] [method=GET] connection has been accepted"

  let res : List (String × String) <- getScgiRequest conn
    |>.tryCatch (λ err => throw err)
  res.forM $ λ x => log.debug s!"{x.1} = {x.2}"

  sendScgiResponse conn "Status: 200 OK\r\nContent-Type: text/html\r\n\r\n" "<h1>foo</h1>\n"
    |>.tryCatch λ err => do
      log.error s!"{err}"
      throw err

  closeFileDescriptor conn

  log.debug "calling: keepAccepting for the next request"
  keepAccepting_old log socket
