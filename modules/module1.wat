(module
  (import "env" "host_print" (func $host_print (param i32)))

  (func $factorial (param $n i32) (result i32)
    (if (result i32)
      (i32.le_s (local.get $n) (i32.const 1))
      (then (i32.const 1))
      (else
        (i32.mul
          (local.get $n)
          (call $factorial
            (i32.sub (local.get $n) (i32.const 1))
          )
        )
      )
    )
  )

  (func (export "run")
    (call $host_print
      (call $factorial (i32.const 5))
    )
  )
)
