def when (cond : Bool) (action : IO Unit) : IO Unit :=
  if cond
    then action
    else pure ()
