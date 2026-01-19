(module
  (import "env" "host_print" (func $host_print (param i32)))

  (func (export "run")
    (local $sum i32)
    (local $i i32)

    (local.set $sum (i32.const 0))
    (local.set $i (i32.const 1))

    (loop $loop
      (local.set $sum
        (i32.add (local.get $sum) (local.get $i))
      )

      (local.set $i
        (i32.add (local.get $i) (i32.const 1))
      )

      (br_if $loop
        (i32.le_s (local.get $i) (i32.const 5))
      )
    )

    (call $host_print (local.get $sum))
  )
)
