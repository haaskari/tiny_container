Motivation:

This small application shows how to actually abstract Linux file system . The "tiny_container" shows basic file abstraction concept behind the containers like "Docker"etc. 

Mechanism and how containers use it
"Mount namespaces":	
Each container sees its own filesystem tree

"OverlayFS":	
Image layers + writable container layer

"pivot_root":
Switch into the container’s root filesystem

"Bind mounts" 
Map host directories into the container

"tmpfs"	
 Provide ephemeral directories (/run, /tmp)
 
 Running the tiny_container:
 Just run the "build.sh" script.
