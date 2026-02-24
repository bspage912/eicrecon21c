#!/bin/bash

ETAMIN=$1
ETAMAX=$2

#for energy in 4.0 5.0 6.0 7.0 7.5 8.0 8.5 9.0 9.5 10.0
for energy in 1.5 2.0 2.5 3.0 3.5
do
    etamin="${ETAMIN#-}"
    etamax="${ETAMAX#-}"

    fileNamePion=pfrich_pion_${etamax}-${etamin}_${energy}GeV.hepmc
    #fileNameKaon=pfrich_kaon_${etamax}-${etamin}_${energy}GeV.hepmc
    fileNameElec=pfrich_elec_${etamax}-${etamin}_${energy}GeV.hepmc

    root -l "hepmc-writer-single-track.C(\"${fileNamePion}\",2500,211,${energy},${energy},${ETAMIN},${ETAMAX},0,2*M_PI)"

    #root -l "hepmc-writer-single-track.C(\"${fileNameKaon}\",2500,321,${energy},${energy},${ETAMIN},${ETAMAX},0,2*M_PI)"

    root -l "hepmc-writer-single-track.C(\"${fileNameElec}\",2500,11,${energy},${energy},${ETAMIN},${ETAMAX},0,2*M_PI)"

done
