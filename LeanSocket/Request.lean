-- TODO TOCTTOU

def readHeaderLength (socket : IO.FS.Stream) : IO Nat := do
  pure 0

def readHeader (socket : IO.FS.Stream) : IO (List (String × String)) := do
  pure (List.nil)

def readBody (socket : IO.FS.Stream) : IO ByteArray := do
  pure ByteArray.empty
