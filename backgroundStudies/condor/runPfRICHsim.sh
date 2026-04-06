#!/bin/bash

# $ ./runPfRICHsim.sh ProcessName fullPathToHepMC runnumber eventsToProcess eventsToSkip

#------------------------  
# source environment
#------------------------  
/direct/eic+u/bpage/EPIC/eic-shell --version 25.12.0-stable<< EOF

export BaseDirectory=/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c

cd \${BaseDirectory}
. EICrecon/irt-sandbox/environ.sh

echo ------------------------
echo \$SINGULARITY_NAME
which npsim 
echo ------------------------

export process=${1}
export hepmc=${2}
export runnum=${3}
export numevents=${4}
export numskip=${5}

#------------------------
# simulation setup
#------------------------ 
export detVersion=full
export detector=\${BaseDirectory}/prefix/share/epic/epic_\${detVersion}.xml
export workDirectory=\${BaseDirectory}/backgroundStudies
export output=\${workDirectory}/simOut
export jobdir="\${process}"_"\${runnum}"

#------------------------
# Setup work directory
#------------------------
cd \${workDirectory}
mkdir \${jobdir}
cd \${jobdir}

echo ------------------------
echo  run npsim
echo ------------------------

npsim --runType run\
      --compactFile "\${detector}"\
      --outputFile ./sim"\${process}"_"\${runnum}"_"\${detVersion}".edm4hep.pfrich.root\
      --part.userParticleHandler= --inputFiles "\${hepmc}"\
      -N "\${numevents}"\
      --skipNEvents "\${numskip}"\


echo ------------------------
echo  clean up
echo ------------------------ 

mv sim"\${process}"_"\${runnum}"_"\${detVersion}".edm4hep.pfrich.root "\${output}"

cd ../
rm -rf \${jobdir}

echo ------------------------
echo  bye
echo ------------------------

exit
EOF
