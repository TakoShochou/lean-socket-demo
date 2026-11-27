import Init.System.IO
import LeanSocket.FFI

namespace Logger
  inductive LogLevel where
    | emergency | alert | critical | error | warning | notice | info | debug
    deriving Repr, DecidableEq, Ord

  def LogLevel.toNat : LogLevel → Nat
    | .emergency => 0
    | .alert     => 1
    | .critical  => 2
    | .error     => 3
    | .warning   => 4
    | .notice    => 5
    | .info      => 6
    | .debug     => 7

  def LogLevel.toString: LogLevel → String
    | .emergency => "EMERGENCY"
    | .alert     => "ALERT"
    | .critical  => "CRITICAL"
    | .error     => "ERROR"
    | .warning   => "WARNING"
    | .notice    => "NOTICE"
    | .info      => "INFO"
    | .debug     => "DEBUG"

  instance : ToString LogLevel := ⟨LogLevel.toString⟩

  class LoggerM m [Monad m] (Λ : LogLevel) where
    logLevel  := Λ
    write  : LogLevel → String -> m PUnit
    log    : LogLevel → String → m PUnit
      := λ l m =>
        if l.toNat ≤ logLevel.toNat
        then write l m
        else pure ()
    emergency : String → m PUnit := log .emergency
    alert     : String → m PUnit := log .alert
    critical  : String → m PUnit := log .critical
    error     : String → m PUnit := log .error
    warning   : String → m PUnit := log .warning
    notice    : String → m PUnit := log .notice
    info      : String → m PUnit := log .info
    debug     : String → m PUnit := log .debug
end Logger



namespace NoopLogger
  instance {m Λ} [Monad m] : Logger.LoggerM m Λ where
  write _ _ := pure ()
end NoopLogger



namespace StderrLogger
  instance: Logger.LoggerM IO Λ where
    write l m := do
      let stderr ← IO.getStderr
      let now ← getCurrentTimeUTC |>.tryCatch λ _ => do
        stderr.putStrLn "[ERROR] failed to getCurrentTimeUTC"
        pure ""
      stderr.putStrLn s!"{now} [{l}] {m}"
end StderrLogger
