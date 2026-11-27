@[extern "get_current_time_utc"]
opaque getCurrentTimeUTC : IO String
--^ TODO make String to PlainDateTime

@[extern "get_should_shutdown_flag"]
opaque getShouldShutdownFlag : IO Bool

@[extern "register_shutdown_handler"]
opaque registerShutdownHandler : IO Unit

@[extern "close_file_descriptor"]
opaque closeFileDescriptor (conn : @&UInt32) : IO Unit

@[extern "accept_socket"]
opaque acceptSocket (socket : @&UInt32) : IO UInt32

@[extern "get_scgi_request"]
opaque getScgiRequest (conn : @&UInt32) : IO (List (String × String))

@[extern "send_scgi_response"]
opaque sendScgiResponse
  (conn : @&UInt32)
  (header : @&String)
  (body :@String)
  : IO Unit
