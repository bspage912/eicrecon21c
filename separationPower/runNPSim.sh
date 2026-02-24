#!/bin/bash

etamin=$1
etamax=$2

#for energy in 4.0 5.0 6.0 7.0 7.5 8.0 8.5 9.0 9.5 10.0
for energy in 1.5 2.0 2.5 3.0 3.5
do

    npsim --runType run --compactFile /gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/share/epic/epic_tracking_and_pfrich.xml --outputFile ./simPion_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root --part.userParticleHandler= --inputFiles ./pfrich_pion_${etamax}-${etamin}_${energy}GeV.hepmc -N 2500

    #npsim --runType run --compactFile /gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/share/epic/epic_tracking_and_pfrich.xml --outputFile ./simKaon_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root --part.userParticleHandler= --inputFiles ./pfrich_kaon_${etamax}-${etamin}_${energy}GeV.hepmc -N 2500

    npsim --runType run --compactFile /gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/share/epic/epic_tracking_and_pfrich.xml --outputFile ./simElec_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root --part.userParticleHandler= --inputFiles ./pfrich_elec_${etamax}-${etamin}_${energy}GeV.hepmc -N 2500

done
